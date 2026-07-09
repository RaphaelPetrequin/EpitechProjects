/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** client
*/

#ifdef _WIN32
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT 0x0601 // Windows 7 target
    #endif
        
    #define ASIO_STANDALONE
    #include <winsock2.h> // MUST be included before windows.h
    #include <windows.h>
#endif

#include "client/client.hpp"
#include "engine/logger/Logger.hpp"
#include "exception/ClientException.hpp"

/**
 * Client's main loop using only RayLib and R-Type game logic for now
 * - create Coordinator + Renderer
 * - create Game instance
 * - loop:
 *   - beginFrame
 *   - clear
 *   - gather input state
 *   - game.update(dt, input)
 *   - game.render(renderer)
 *   - endFrame
 */
namespace client
{
    Client::Client(std::string game_path, const std::string& server_ip, int server_port)
        : _eng(), _raylibRenderer(renderer::clientConfig), _renderer(_raylibRenderer), _loader(game_path), _clientBus(engine::eventBus::EventBusManager::getBus(engine::eventBus::CLIENT_EVENT_BUS)), _gamePtr(_loader.createGame(_eng, _renderer, {{engine::eventBus::CLIENT_EVENT_BUS, _clientBus}})), _net(_io_context, 0), _azureApi(), _proto(_net), _server_endpoint(asio::ip::make_address(server_ip), server_port)
    {
        if (!_gamePtr)
        {
            THROW_CLIENT_EXCEPTION("Failed to create game instance");
        }
        _playerState.fill(false);

        // Subscribe to RoomConnectionEvent
        _clientBus->subscribe<engine::event::RoomConnectionEvent>(
            [this](const engine::event::RoomConnectionEvent& event) {
                this->handleRoomConnectionEvent(event);
            });

        // Register the client event bus with the game
        if (_gamePtr)
            _gamePtr->addKnownBus("ClientBus", _clientBus);
    }

    void Client::handleRoomConnectionEvent(const engine::event::RoomConnectionEvent& event)
    {
        LOG_INFO_TO_FILE("Received RoomConnectionEvent: IP=" + event.ipAddress + ", Private IP=" + event.privateIpAddress + ", Port=" + std::to_string(event.port));
        _proto.changeAddress(udp::endpoint(asio::ip::make_address(event.ipAddress), event.port));

        std::string myIp = _azureApi.getPublicIP();
        if (myIp == event.ipAddress)
        {
            LOG_INFO_TO_FILE("Server is local, using private IP address");
            _proto.changeAddress(udp::endpoint(asio::ip::make_address(event.privateIpAddress), event.port));
        }
        else
        {
            std::string message = "Server is remote, using public IP address: My ip is " + myIp + ", server ip is " + event.ipAddress;
            LOG_INFO_TO_FILE(message);
            _proto.changeAddress(udp::endpoint(asio::ip::make_address(event.ipAddress), event.port));
        }
        _playerState.fill(false);

        // Load keybindings from config file
        game::keybindings::KeyBindingsManager::getInstance().loadKeyBindings(&_renderer);
    }

    void Client::runNetwork()
    {
        try
        {
            _net.getContext().run();
        }
        catch (const std::exception& e)
        {
            std::cerr << e.what() << std::endl;
        }
    }

    void Client::stopNetwork()
    {
        try
        {
            _net.getContext().stop();

            if (_networkThread.joinable())
            {
                _networkThread.join();
            }
        }
        catch (const std::exception& e)
        {
            std::cerr << "Client::stopNetwork exception: " << e.what() << std::endl;
        }
    }

    void Client::connectToServer(std::atomic<bool>& is_running)
    {
        const int initialWait = 5; // seconds
        const int increment   = 3; // backoff increment
        const int maxAttempts = 0; // 0 = infinite retries

        int attempt  = 0;
        int waitTime = initialWait;

        initHandlers();
        // Start async receive loop
        _proto.start();

        // Retry loop with Ctrl+C handling
        while (is_running && (attempt < maxAttempts || maxAttempts == 0))
        {
            std::cout << "[CLIENT] Sending WAITING_CONNECTION (attempt " << attempt + 1 << ")\n";
            _proto.send<Client_fbs::WAITING_CONNECTION>(0, 1);

            int waited = 0;
            while (waited < waitTime && !_connectedFlag && is_running)
            {
                _net.getContext().poll();
                std::this_thread::sleep_for(std::chrono::seconds(1));
                waited++;
            }

            if (!is_running)
            {
                std::cout << "[CLIENT] Connection attempt cancelled by user.\n";
                break;
            }

            if (_connectedFlag)
                return; // handshake successful

            std::cerr << "[CLIENT] No response, retrying in " << waitTime << " seconds...\n";
            std::this_thread::sleep_for(std::chrono::seconds(waitTime));
            waitTime += increment;
            attempt++;
        }

        if (!is_running)
        {
            std::cout << "[CLIENT] Exiting connection attempts gracefully.\n";
            return;
        }

        if (!_connectedFlag)
            THROW_CLIENT_EXCEPTION("Failed to connect to server after multiple attempts");
    }

    void Client::disconnectFromServer()
    {
        _proto.send<Client_fbs::DISCONNECTION>(_id, 0);
    }

    void Client::_sendSceneUpdateToServer(int sceneId)
    {
        LOG_DEBUG_TO_FILE("Sending scene change to server: " + std::to_string(sceneId));
        _proto.send<Shared_fbs::SCENE>(_id, sceneId);
    }

    void Client::_sendUpdateToServer(const game::core::InputState& in)
    {
        static auto lastFullStateTime = std::chrono::steady_clock::now();

        std::array<bool, static_cast<size_t>(PlayerState::COUNT)> current{
            in.left, in.right, in.up, in.down, in.shoot};

        // Send individual key state changes
        for (size_t i = 0; i < current.size(); ++i)
        {
            if (current[i] != _playerState[i]) // only send on change
            {
                uint8_t state = current[i] ? 1 : 0; // 1=START, 0=STOP
                switch (static_cast<PlayerState>(i))
                {
                    case PlayerState::LEFT:
                        _proto.send<Shared_fbs::LEFT>(_id, state);
                        break;
                    case PlayerState::RIGHT:
                        _proto.send<Shared_fbs::RIGHT>(_id, state);
                        break;
                    case PlayerState::UP:
                        _proto.send<Shared_fbs::UP>(_id, state);
                        break;
                    case PlayerState::DOWN:
                        _proto.send<Shared_fbs::DOWN>(_id, state);
                        break;
                    case PlayerState::SHOOT:
                        _proto.send<Shared_fbs::SHOOT>(_id, state);
                        break;
                    default:
                        break;
                }
                _playerState[i] = current[i]; // update last known state
            }
        }

        // Send full PLAYER_ALL_STATE every 1.5 seconds
        auto now     = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastFullStateTime);
        if (elapsed.count() >= 1500)
        {
            _proto.send<Shared_fbs::PLAYER_ALL_STATE>(
                _id,
                current[static_cast<size_t>(PlayerState::UP)] ? 1 : 0,
                current[static_cast<size_t>(PlayerState::DOWN)] ? 1 : 0,
                current[static_cast<size_t>(PlayerState::LEFT)] ? 1 : 0,
                current[static_cast<size_t>(PlayerState::RIGHT)] ? 1 : 0,
                current[static_cast<size_t>(PlayerState::SHOOT)] ? 1 : 0);
            lastFullStateTime = now;
        }
    }

    void Client::serverLoop(std::atomic<bool>& is_running)
    {
        static bool isFirstRun = true;

        if (!this->_proto.isInitialized() || !isFirstRun)
            return;
        isFirstRun = false;

        this->connectToServer(is_running);

        // Launch background network thread (runNetwork blocks)
        _networkThread = std::thread([this]() {
            runNetwork();
        });

        LOG_INFO_TO_FILE("Client connected with ID=" + std::to_string(this->getClientId()) + " on stage " + std::to_string(_clientStage));
        this->setGameClientId(this->getClientId());
        this->startGameStage(_clientStage);
    }

    void Client::gameLoop(std::atomic<bool>& is_running)
    {
        const float fixedDt      = 1.0f / 60.0f; // 60 updates per second
        const float maxFrameTime = 0.25f;        // cap to avoid spiral of death
        float       acc          = 0.0f;

        static int lastSceneId = -1;
        while (!_renderer.shouldClose() && is_running)
        {
            // Poll input events each frame so gamepad/joystick state is up-to-date
            serverLoop(is_running);
            float frameTime = _renderer.beginFrame();
            if (frameTime > maxFrameTime)
                frameTime = maxFrameTime;
            acc += frameTime;

            game::core::InputState in{};
            auto&                  keyManager = game::keybindings::KeyBindingsManager::getInstance();
            in.left                           = _renderer.isKeyDown(keyManager.getKeyForAction("Move Left"));
            in.right                          = _renderer.isKeyDown(keyManager.getKeyForAction("Move Right"));
            in.up                             = _renderer.isKeyDown(keyManager.getKeyForAction("Move Up"));
            in.down                           = _renderer.isKeyDown(keyManager.getKeyForAction("Move Down"));
            in.shoot                          = _renderer.isKeyDown(keyManager.getKeyForAction("Shoot"));

            if (_renderer.isControllerConnected())
            {
                float horizontal = _renderer.getControllerAxisValue(0);
                float vertical   = _renderer.getControllerAxisValue(1);
                in.left  = in.left  || (horizontal < -0.4f);
                in.right = in.right || (horizontal > 0.4f);
                in.up    = in.up    || (vertical < -0.4f);
                in.down  = in.down  || (vertical > 0.4f);
                in.shoot = in.shoot || (_renderer.getControllerAxisValue(5) > 0.4f); // Right trigger
            }

            // Copy player inputs safely
            std::unordered_map<unsigned, game::core::InputState> currentInputs;
            {
                std::lock_guard<std::mutex> lock(_playerInputsMutex);
                currentInputs = _playerInputs;
            }
            currentInputs[_id] = in;

            while (acc >= fixedDt)
            {
                // Check for scene change (Happenned in the game update loop)
                if (lastSceneId != _gamePtr->getCurrentSceneId())
                {
                    lastSceneId = _gamePtr->getCurrentSceneId();
                    _sendSceneUpdateToServer(lastSceneId);
                }

                LOG_INFO_TO_PERF_FILE("[START_FRAME]");
                std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
                if (_gamePtr->isCurrentECSScene())
                {
                    _sendUpdateToServer(in);
                    _gamePtr->update(fixedDt, currentInputs);
                }
                else
                {
                    _gamePtr->update(fixedDt, in);
                }
                acc -= fixedDt;
                auto                                     end      = std::chrono::steady_clock::now();
                std::chrono::duration<float, std::milli> duration = end - start;
                LOG_INFO_TO_PERF_FILE("[DURATION] " + std::to_string(duration.count()) + " ms");
                LOG_INFO_TO_PERF_FILE("[END_FRAME]");
            }

            _renderer.clear(0x000000FF);
            _gamePtr->render();
            _renderer.endFrame();
        }

        disconnectFromServer();
    }
} // namespace client
