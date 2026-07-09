/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** server.cpp
*/

#include "server/server.hpp"

#include "engine/logger/Logger.hpp"
#include "config/RuntimeConfig.hpp"

#include <iostream>

#pragma region Constructors / Destructors

Server::Server(asio::io_context& io, short port, std::string gamePath, int stage)
    : _net(io, port), _proto(_net), _serverBus(engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS)), _globalBus(engine::eventBus::EventBusManager::getBus(engine::eventBus::GLOBAL_EVENT_BUS)), _eng(), _raylibRenderer(renderer::serverConfig), _renderer(_raylibRenderer), _gamePath(gamePath), _loader(_gamePath), _gamePtr(_loader.createGame(_eng, _renderer, std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>>{{engine::eventBus::GLOBAL_EVENT_BUS, _globalBus}, {engine::eventBus::SERVER_EVENT_BUS, _serverBus}})), _serverStage(stage)
{
    // -------------------- Handlers registration --------------------
    initHandlers();

    // -------------------- Buses registration --------------------
    registerToBuses();

    // -------------------- Start server --------------------
    startReceive();

    unsigned threadCount = std::thread::hardware_concurrency();
    if (threadCount == 0)
        threadCount = 4;

    for (unsigned i = 0; i < threadCount; ++i)
        _workers.emplace_back([this] { workerLoop(); });

    LOG_DEBUG_TO_FILE("Server initialized on port " + std::to_string(port) + " with " + std::to_string(threadCount) + " worker threads.");
    registerAzureServer(port);
}

Server::~Server()
{
    {
        std::lock_guard<std::mutex> lock(_queue_mutex);
        _running = false;
    }
    _queue_cv.notify_all();
    removeAzureServer();

    for (auto& t : _workers)
        if (t.joinable())
            t.join();

    if (_gamePtr)
    {
        delete _gamePtr;
        _gamePtr = nullptr;
    }
}

#pragma endregion
// --------------------- Buses Registration --------------------
#pragma region BusesRegistration

void Server::registerToBuses()
{
    // Subscribe global bus to EnemySpawnEvent to forward to all clients
    _serverBus->subscribe<engine::event::EnemySpawnEvent>(
        [this](const engine::event::EnemySpawnEvent& event) {
            sendEnemyCreation(event.id, event.type, event.x, event.y, event.frequence, event.amplification, event.phase, event.movementType);
        });

    _serverBus->subscribe<engine::event::TriPointEnemySpawnEvent>(
        [this](const engine::event::TriPointEnemySpawnEvent& event) {
            sendTriPointEnemyCreation(event.id, event.type, event.originX, event.originY, event.point1X, event.point1Y, event.point2X, event.point2Y);
        });

    _serverBus->subscribe<engine::event::ScoreUpdateEvent>(
        [this](const engine::event::ScoreUpdateEvent& event) {
            sendScoreUpdate(event.score);
        });

    _serverBus->subscribe<engine::event::PowerUpSpawnEvent>(
        [this](const engine::event::PowerUpSpawnEvent& event) {
            sendPowerUpSpawn(event.powerUpType, event.x, event.y);
        });

    // Create per-player event buses
    for (int i = 0; i < MAX_CLIENTS; ++i)
    {
        std::string name = engine::eventBus::SERVER_EVENT_BUS + "_PLAYER" + std::to_string(i);
        auto        bus  = engine::eventBus::EventBusManager::getBus(name);
        _playerBuses[i]  = bus;

        // Subscribe each player bus to EnemySpawnEvent to forward to the specific client
        _playerBuses[i]->subscribe<engine::event::EnemySpawnEvent>(
            [this, i](const engine::event::EnemySpawnEvent& event) {
                sendEnemyCreation(event.id, event.type, event.x, event.y, event.frequence, event.amplification, event.phase, event.movementType, i);
            });

        _playerBuses[i]->subscribe<engine::event::TriPointEnemySpawnEvent>(
            [this, i](const engine::event::TriPointEnemySpawnEvent& event) {
                sendTriPointEnemyCreation(event.id, event.type, event.originX, event.originY, event.point1X, event.point1Y, event.point2X, event.point2Y, i);
            });

        // Add the bus to known buses for the game
        if (_gamePtr)
            _gamePtr->addKnownBus(name, bus);
    }
}

#pragma endregion
// --------------------- Handlers Registration --------------------
#pragma region HandlersRegistration

void Server::initHandlers()
{
    using Msg = Client_fbs::Message;

    _proto.registerDecodedHandler<Msg, Client_fbs::WAITING_CONNECTION>(
        [this](const Client_fbs::WAITING_CONNECTION* msg, unsigned clientId, const udp::endpoint& sender) {
            handleWaitingConnection(msg, clientId, sender);
        },
        &Msg::payload_as_Client_fbs_WAITING_CONNECTION);

    _proto.registerDecodedHandler<Msg, Client_fbs::DISCONNECTION>(
        [this](const Client_fbs::DISCONNECTION* msg, unsigned clientId, const udp::endpoint& sender) {
            handleDisconnection(msg, clientId, sender);
        },
        &Msg::payload_as_Client_fbs_DISCONNECTION);

    _proto.registerDecodedHandler<Msg, Shared_fbs::PLAYER_ALL_STATE>(
        [this](const Shared_fbs::PLAYER_ALL_STATE* msg, unsigned clientId, const udp::endpoint& sender) {
            handlePlayerAllState(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_PLAYER_ALL_STATE);

    _proto.registerDecodedHandler<Msg, Shared_fbs::UP>(
        [this](const Shared_fbs::UP* msg, unsigned clientId, const udp::endpoint& sender) {
            handleUp(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_UP);

    _proto.registerDecodedHandler<Msg, Shared_fbs::DOWN>(
        [this](const Shared_fbs::DOWN* msg, unsigned clientId, const udp::endpoint& sender) {
            handleDown(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_DOWN);

    _proto.registerDecodedHandler<Msg, Shared_fbs::LEFT>(
        [this](const Shared_fbs::LEFT* msg, unsigned clientId, const udp::endpoint& sender) {
            handleLeft(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_LEFT);

    _proto.registerDecodedHandler<Msg, Shared_fbs::RIGHT>(
        [this](const Shared_fbs::RIGHT* msg, unsigned clientId, const udp::endpoint& sender) {
            handleRight(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_RIGHT);

    _proto.registerDecodedHandler<Msg, Shared_fbs::SHOOT>(
        [this](const Shared_fbs::SHOOT* msg, unsigned clientId, const udp::endpoint& sender) {
            handleShoot(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_SHOOT);

    _proto.registerDecodedHandler<Msg, Shared_fbs::SCENE>(
        [this](const Shared_fbs::SCENE* msg, unsigned clientId, const udp::endpoint& sender) {
            handleScene(msg, clientId, sender);
        },
        &Msg::payload_as_Shared_fbs_SCENE);
}

#pragma endregion
// -------------------- GameLoop --------------------
#pragma region GameLoop

void Server::gameLoop(std::atomic<bool>& is_running)
{
    const float fixedDt      = 1.0f / 60.0f;
    const float maxFrameTime = 0.25f;
    float       acc          = 0.0f;

    if (_gamePtr)
        _gamePtr->startGameStage(_serverStage);

    while (!_renderer.shouldClose() && is_running)
    {
        float frameTime = _renderer.beginFrame();
        if (frameTime > maxFrameTime)
            frameTime = maxFrameTime;
        acc += frameTime;

        // Copy player inputs safely
        std::unordered_map<unsigned, PlayerInput> currentInputs;
        {
            std::lock_guard<std::mutex> lock(_playerInputsMutex);
            currentInputs = _playerInputs;
        }

        std::unordered_map<unsigned, game::core::InputState> in = {};
        for (auto& [playerId, input] : currentInputs)
        {
            in[playerId].left  = input.left;
            in[playerId].right = input.right;
            in[playerId].up    = input.up;
            in[playerId].down  = input.down;
            in[playerId].shoot = input.shoot;
        }

        while (acc >= fixedDt)
        {
            LOG_INFO_TO_PERF_FILE("[START_SERVER_FRAME]");
            std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
            if (_gamePtr)
                _gamePtr->update(fixedDt, in);
            acc -= fixedDt;
            auto                                     end      = std::chrono::steady_clock::now();
            std::chrono::duration<float, std::milli> duration = end - start;
            LOG_INFO_TO_PERF_FILE("[DURATION] " + std::to_string(duration.count()) + " ms");
            LOG_INFO_TO_PERF_FILE("[END_SERVER_FRAME]");
        }

        _renderer.clear(0x000000FF);
        if (_gamePtr)
            _gamePtr->render();
        _renderer.endFrame();
    }
}

#pragma endregion
// -------------------- Networking --------------------
#pragma region Networking

void Server::startReceive()
{
    _net.async_receive([this](const std::vector<uint8_t>& data, const udp::endpoint& sender) {
        Message msg{data, sender};
        {
            std::lock_guard<std::mutex> lock(_queue_mutex);
            _msg_queue.push(std::move(msg));
        }
        _queue_cv.notify_one();

        if (_running)
            startReceive();
    });
}

void Server::workerLoop()
{
    while (true)
    {
        Message msg;
        {
            std::unique_lock<std::mutex> lock(_queue_mutex);
            _queue_cv.wait(lock, [this] { return !_msg_queue.empty() || !_running; });
            if (!_running && _msg_queue.empty())
                break;
            msg = std::move(_msg_queue.front());
            _msg_queue.pop();
        }
        handleMessage(msg);
    }
}

#pragma endregion
// -------------------- Handlers --------------------
#pragma region Handlers

void Server::handleMessage(const Message& msg)
{
    if (msg.data.size() <= 4)
    {
        return;
    }

    const uint8_t* payloadData = msg.data.data() + 4;
    size_t         payloadSize = msg.data.size() - 4;

    std::vector<uint8_t> payload(payloadData, payloadData + payloadSize);
    _proto.handleReceive(payload, msg.sender);
}

void Server::handleWaitingConnection(const Client_fbs::WAITING_CONNECTION* msg, unsigned, const udp::endpoint& sender)
{
    if (!msg)
    {
        return;
    }

    if (_clients.size() >= MAX_CLIENTS)
    {
        _proto.send<Server_fbs::CANNOT_CONNECT>(sender, 0, 1);
        return;
    }

    unsigned id;
    if (_free_ids.empty())
        id = ++_last_id;
    else
    {
        id = _free_ids.front();
        _free_ids.pop();
    }
    {
        std::lock_guard<std::mutex> lock(_clients_mutex);
        _clients[sender] = id;
    }

    LOG_INFO_TO_FILE("[Player " + std::to_string(id) + "] connected from " + sender.address().to_string() + ":" + std::to_string(sender.port()));
    _proto.send<Server_fbs::CAN_CONNECT>(sender, id, 1, _serverStage);
    {
        std::lock_guard<std::mutex> lock(_clients_mutex);
        _currentPlayers = _clients.size();
    }
    updateAzureServerInfo();
}

void Server::handleDisconnection(const Client_fbs::DISCONNECTION* /*msg*/, unsigned clientId, const udp::endpoint& sender)
{
    {
        std::lock_guard<std::mutex> lock(_clients_mutex);
        auto it = _clients.find(sender);
        if (it != _clients.end())
        {
            LOG_INFO_TO_FILE("[Player " + std::to_string(clientId) + "] disconnected");
            _clients.erase(it);
            if (_gamePtr)
                _gamePtr->removePlayer(clientId);
            _free_ids.push(clientId);
            // TODO: Implement player removal logic
            // sendPlayerRemoval(clientId);
        }
        _currentPlayers = _clients.size();
    }
    updateAzureServerInfo();
}

void Server::handlePlayerAllState(const Shared_fbs::PLAYER_ALL_STATE* msg, unsigned clientId, const udp::endpoint& sender)
{
    if (!msg)
        return;
    _playerInputs[clientId].up    = msg->up();
    _playerInputs[clientId].down  = msg->down();
    _playerInputs[clientId].left  = msg->left();
    _playerInputs[clientId].right = msg->right();
    _playerInputs[clientId].shoot = msg->shoot();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] sent all its state");
    // SEND CALLBACK TO clientId with 1
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
    sendPlayerStates<Shared_fbs::PLAYER_ALL_STATE>(clientId, msg);
    sendPlayerPositions();
}

void Server::handleUp(const Shared_fbs::UP* msg, unsigned clientId, const udp::endpoint& sender)
{
    if (!msg)
        return;
    std::lock_guard<std::mutex> lock(_playerInputsMutex);
    _playerInputs[clientId].up = msg->state();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] UP state changed to " + std::to_string(msg->state()));
    // SEND CALLBACK TO clientId with 1
    sendPlayerStates<Shared_fbs::UP>(clientId, msg);
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
}

void Server::handleDown(const Shared_fbs::DOWN* msg, unsigned clientId, const udp::endpoint& sender)
{
    if (!msg)
        return;
    std::lock_guard<std::mutex> lock(_playerInputsMutex);
    _playerInputs[clientId].down = msg->state();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] DOWN state changed to " + std::to_string(msg->state()));
    // SEND CALLBACK TO clientId with 1
    sendPlayerStates<Shared_fbs::DOWN>(clientId, msg);
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
}

void Server::handleLeft(const Shared_fbs::LEFT* msg, unsigned clientId, const udp::endpoint& sender)
{
    if (!msg)
        return;
    std::lock_guard<std::mutex> lock(_playerInputsMutex);
    _playerInputs[clientId].left = msg->state();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] LEFT state changed to " + std::to_string(msg->state()));
    // SEND CALLBACK TO clientId with 1
    sendPlayerStates<Shared_fbs::LEFT>(clientId, msg);
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
}

void Server::handleRight(const Shared_fbs::RIGHT* msg, unsigned clientId, const udp::endpoint& sender)
{
    if (!msg)
        return;
    std::lock_guard<std::mutex> lock(_playerInputsMutex);
    _playerInputs[clientId].right = msg->state();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] RIGHT state changed to " + std::to_string(msg->state()));
    // SEND CALLBACK TO clientId with 1
    sendPlayerStates<Shared_fbs::RIGHT>(clientId, msg);
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
}

void Server::handleShoot(const Shared_fbs::SHOOT* msg, unsigned clientId, const udp::endpoint& sender)
{
    if (!msg)
        return;
    std::lock_guard<std::mutex> lock(_playerInputsMutex);
    _playerInputs[clientId].shoot = msg->state();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] SHOOT state changed to " + std::to_string(msg->state()));
    // SEND CALLBACK TO clientId with 1
    sendPlayerStates<Shared_fbs::SHOOT>(clientId, msg);
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
}

void Server::handleScene(const Shared_fbs::SCENE* msg, unsigned clientId, const udp::endpoint& sender)
{
    static std::vector<int> alreadyConnectedClients = {};
    if (!msg)
        return;
    int scene = msg->scene_id();
    LOG_DEBUG_TO_FILE("[Player " + std::to_string(clientId) + "] changed to scene " + std::to_string(scene) + " server scene is " + std::to_string(_gamePtr ? _gamePtr->getCurrentSceneId() : -1));

    // Player changed to game scene 1
    if (_gamePtr && scene == _gamePtr->getCurrentSceneId())
    {
        bool isFirstConnection = false;
        if (std::find(alreadyConnectedClients.begin(), alreadyConnectedClients.end(), clientId) == alreadyConnectedClients.end()) {
            isFirstConnection = true;
        }
        if (isFirstConnection)
        {
            if (_gamePtr)
                _gamePtr->addPlayer(clientId); // Add player to the game
            alreadyConnectedClients.push_back(clientId);
        }
        auto [x, y] = _gamePtr ? _gamePtr->getPlayerPosition(clientId) : std::pair<int,int>{0,0};
        sendNewPlayer(clientId, x, y);
        sendExistingPlayers(clientId, sender);
    sendScoreUpdate(_gamePtr ? _gamePtr->getSceneScore() : 0);

        // Subscribe to per-player bus for enemy spawn events ( Allow to get the enemy that other client already got )
        {
            auto it = _playerBuses.find(clientId);
            if (it != _playerBuses.end() && it->second)
            {
                it->second->subscribe<engine::event::EnemySpawnEvent>(
                    [this, clientId](const engine::event::EnemySpawnEvent& event) {
                        sendEnemyCreation(event.id, event.type, event.x, event.y, event.frequence, event.amplification, event.phase, event.movementType, clientId);
                    });
            }
        }

        {
            auto it = _playerBuses.find(clientId);
            if (it != _playerBuses.end() && it->second)
            {
                it->second->subscribe<engine::event::PowerUpSpawnEvent>(
                    [this, clientId](const engine::event::PowerUpSpawnEvent& event) {
                        sendPowerUpSpawn(event.powerUpType, event.x, event.y, clientId);
                    });
            }
        }

        _serverBus->publish<engine::event::PlayerConnectionEvent>(
            engine::event::PlayerConnectionEvent{static_cast<int>(clientId)});

    }
    _proto.send<Shared_fbs::CALLBACK>(sender, clientId, 1);
}

#pragma endregion
// -------------------- Sending Messages --------------------
#pragma region SendingMessages

void Server::sendNewPlayer(int playerId, int x, int y)
{
    std::lock_guard<std::mutex> lock(_clients_mutex);
    for (const auto& [endpoint, id] : _clients)
    {
        const udp::endpoint& sender = endpoint;

        _proto.send<Shared_fbs::PLAYER_POSITIONS>(sender, id, playerId, x, y);
    }
}

void Server::sendExistingPlayers(int newPlayerId, const udp::endpoint& sender)
{
    std::lock_guard<std::mutex> lock(_clients_mutex);
    for (const auto& [endpoint, id] : _clients)
    {
        if (id == newPlayerId)
            continue; // Skip sending the new player itself
        auto [x, y] = _gamePtr ? _gamePtr->getPlayerPosition(id) : std::pair<int,int>{0,0};
        _proto.send<Shared_fbs::PLAYER_POSITIONS>(sender, newPlayerId, id, x, y);
    }
}

// void Server::sendPlayerRemoval(int disconnectedId)
// {
//     for (const auto& [endpoint, id] : _clients)
//     {
//         if (id == disconnectedId)
//             continue;
//         const udp::endpoint& sender = endpoint;

//         _proto.send<Client_fbs::DISCONNECTION>(sender, id, 1);
//     }
// }

void Server::sendEnemyCreation(
    int      enemyId,
    uint8_t  type,
    int      x,
    int      y,
    float    frequence,
    float    amplification,
    float    phase,
    uint8_t  movementType,
    unsigned clientId)
{
    std::lock_guard<std::mutex> lock(_clients_mutex);
    if (clientId != 0)
    {
        for (const auto& [endpoint, id] : _clients)
        {
            if (id == clientId)
            {
                const udp::endpoint& sender = endpoint;

                _proto.send<Shared_fbs::ENEMY_STATE>(
                    sender,
                    id,            // client ID (unsigned)
                    enemyId,       // int
                    type,          // uint8_t
                    x,             // int
                    y,             // int
                    frequence,     // float
                    amplification, // float
                    phase,         // float
                    movementType   // uint8_t
                );
                break;
            }
        }
        return;
    }

    // Broadcast to all clients
    for (const auto& [endpoint, id] : _clients)
    {
        const udp::endpoint& sender = endpoint;

        _proto.send<Shared_fbs::ENEMY_STATE>(
            sender,
            id,
            enemyId,
            type,
            x,
            y,
            frequence,
            amplification,
            phase,
            movementType);
    }
}

void Server::sendTriPointEnemyCreation(
    int      enemyId,
    uint8_t  type,
    int      spawnX,
    int      spawnY,
    int      controlX,
    int      controlY,
    int      targetX,
    int      targetY,
    unsigned clientId)
{
    std::lock_guard<std::mutex> lock(_clients_mutex);
    if (clientId != 0)
    {
        for (const auto& [endpoint, id] : _clients)
        {
            if (id == clientId)
            {
                const udp::endpoint& sender = endpoint;

                _proto.send<Shared_fbs::TRI_POINT_ENEMY>(
                    sender,
                    id,       // client ID (unsigned)
                    enemyId,  // int
                    type,     // uint8_t
                    spawnX,   // int
                    spawnY,   // int
                    controlX, // int
                    controlY, // int
                    targetX,  // int
                    targetY); // int
                break;
            }
        }
        return;
    }
    // Broadcast to all clients
    for (const auto& [endpoint, id] : _clients)
    {
        const udp::endpoint& sender = endpoint;

        _proto.send<Shared_fbs::TRI_POINT_ENEMY>(
            sender,
            id,
            enemyId,
            type,
            spawnX,
            spawnY,
            controlX,
            controlY,
            targetX,
            targetY);
    }
}

void Server::sendScoreUpdate(int score)
{
    // Broadcast to all clients
    std::lock_guard<std::mutex> lock(_clients_mutex);
    for (const auto& [endpoint, id] : _clients)
    {
        const udp::endpoint& sender = endpoint;

        _proto.send<Shared_fbs::GAME_SCORE>(
            sender,
            id,
            score);
    }
}

void Server::sendPowerUpSpawn(int type, int x, int y, unsigned clientId)
{
    std::lock_guard<std::mutex> lock(_clients_mutex);
    if (clientId != 0)
    {
        for (const auto& [endpoint, id] : _clients)
        {
            if (id == clientId)
            {
                const udp::endpoint& sender = endpoint;

                _proto.send<Shared_fbs::POWER_UP>(
                    sender,
                    id,        // client ID (unsigned)
                    type,      // int
                    x,         // int
                    y);        // int
                break;
            }
        }
        return;
    }

    // Broadcast to all clients
    for (const auto& [endpoint, id] : _clients)
    {
        const udp::endpoint& sender = endpoint;

        _proto.send<Shared_fbs::POWER_UP>(
            sender,
            id,
            type,
            x,
            y);
    }
}

#pragma endregion

#pragma region AzureServer

void Server::registerAzureServer(short port)
{
    _serverPublicIp     = _azureApi.getPublicIP();
    _serverLocalIp      = _azureApi.getLocalIP();
    _serverName         = "R-Type Server " + _azureApi.getCurrentUser();
    _serverPort         = port;
    LOG_INFO_TO_FILE("Server public IP: " + _serverPublicIp);
    LOG_INFO_TO_FILE("Server local IP: " + _serverLocalIp);
    _azureApi.registerServer(network::azure::AzureServerClass(_serverName, _serverPublicIp, _serverLocalIp, _serverPort, _maxPlayers, _currentPlayers, game::config::RuntimeConfig::getDifficulty(), _serverStage));
}

void Server::updateAzureServerInfo()
{
    _azureApi.registerServer(network::azure::AzureServerClass(_serverName, _serverPublicIp, _serverLocalIp, _serverPort, _maxPlayers, _currentPlayers, game::config::RuntimeConfig::getDifficulty(), _serverStage));
}

void Server::removeAzureServer()
{
    _azureApi.removeServer(network::azure::AzureServerClass(_serverName, _serverPublicIp, _serverLocalIp, _serverPort, _maxPlayers, _currentPlayers, game::config::RuntimeConfig::getDifficulty(), _serverStage));
}

#pragma endregion