/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Client - main game client class
*/

#pragma once

#include "asioWrapper/asioWrapper.hpp"
#include "azure/AzureAPI.hpp"
#include "engine/Coordinator.hpp"
#include "engine/event/RoomConnectionEvent.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "engine/logger/Logger.hpp"
#include "exception/ClientException.hpp"
#include "flatbuffersWrapper/flatbuffersWrapper.hpp"
#include "game/core/IGame.hpp"
#include "game/dlloader/DlLoader.hpp"
#include "game/exception/GameException.hpp"
#include "game/keybindings/KeyBindingsManager.hpp"
#include "protocol/clientProtocol.hpp"
#include "renderer/RaylibRenderer.hpp"

#include <array>
#include <atomic>
#include <chrono>
#include <mutex>
#include <map>
#include <thread>

namespace client
{
    /// Default server IP
    inline constexpr const char* IP_ADDRESS = "127.0.0.1";
    /// Default server port
    constexpr int PORT = 12345;

    /**
     * @class Client
     * @brief Main R-Type client class handling game loop, rendering, and networking
     */
    class Client
    {
      public:
        Client(std::string game_path, const std::string& server_ip = IP_ADDRESS, int server_port = PORT);

        ~Client()
        {
            stopNetwork();
        }

        /**
         * @brief Initialize network message handlers
         */
        void initHandlers();

        /**
         * @brief Run the main game loop
         * @param running Atomic flag used for graceful termination
         */
        void gameLoop(std::atomic<bool>& running);

        /**
         * @brief Main server loop to process incoming messages
         */
        void serverLoop(std::atomic<bool>& is_running);

        /**
         * @brief Connect to the server using FlatBuffers handshake with retry
         */
        void connectToServer(std::atomic<bool>& g_running);

        /**
         * @brief Disconnect gracefully from the server
         */
        void disconnectFromServer();

        /**
         * @brief Run the ASIO event loop
         *
         * This method blocks until @ref stopNetwork is called.
         */
        void runNetwork();

        /**
         * @brief Stop the ASIO event loop
         */
        void stopNetwork();

        /**
         * @brief Set the client ID in the game instance
         * @param id Client ID assigned by the server
         */
        void setGameClientId(int id)
        {
            if (_gamePtr)
                _gamePtr->setId(id);
        }

        void startGameStage(int sceneId)
        {
            if (_gamePtr)
                _gamePtr->startGameStage(sceneId);
        }

        /**
         * @brief Handle room connection events
         * @param event Room connection event
         */
        void handleRoomConnectionEvent(const engine::event::RoomConnectionEvent& event);

        /**
         * @brief Get the client ID
         * @return Client ID assigned by the server
         */
        int getClientId() const
        {
            return _id;
        }

      private:
        /**
         * @brief Send an input update (movement state) to the server
         * @param in Input state to send
         */
        void _sendUpdateToServer(const game::core::InputState& in);

        /**
         * @brief Send a scene change update to the server
         * @param sceneId ID of the new scene
         */
        void _sendSceneUpdateToServer(int sceneId);

        /**
         * The data variable is for now the serialized data from flatbuffers
         * so it deserialized the data before sending the structure of the message
         * see .fbs files to have a view on the datas structures
         */
        void handleCanConnect(const Server_fbs::CAN_CONNECT* msg, unsigned clientId, const udp::endpoint& sender);
        void handleCannotConnect(const Server_fbs::CANNOT_CONNECT* msg, unsigned clientId, const udp::endpoint& sender);
        void handleCallback(const Shared_fbs::CALLBACK* msg, unsigned clientId, const udp::endpoint& sender);
        void handlePlayerPositions(const Shared_fbs::PLAYER_POSITIONS* msg, unsigned clientId, const udp::endpoint& sender);
        void handlePlayerAllState(const Shared_fbs::PLAYER_ALL_STATE* msg, unsigned clientId, const udp::endpoint& sender);
        void handleUp(const Shared_fbs::UP* msg, unsigned clientId, const udp::endpoint& sender);
        void handleDown(const Shared_fbs::DOWN* msg, unsigned clientId, const udp::endpoint& sender);
        void handleLeft(const Shared_fbs::LEFT* msg, unsigned clientId, const udp::endpoint& sender);
        void handleRight(const Shared_fbs::RIGHT* msg, unsigned clientId, const udp::endpoint& sender);
        void handleShoot(const Shared_fbs::SHOOT* msg, unsigned clientId, const udp::endpoint& sender);
        void handleEnemyState(const Shared_fbs::ENEMY_STATE* msg, unsigned clientId, const udp::endpoint& sender);
        void handleTriPointEnemy(const Shared_fbs::TRI_POINT_ENEMY* msg, unsigned clientId, const udp::endpoint& sender);
        void handleGameScore(const Shared_fbs::GAME_SCORE* msg, unsigned clientId, const udp::endpoint& sender);
        void handlePowerUp(const Shared_fbs::POWER_UP* msg, unsigned clientId, const udp::endpoint& sender);

      private:
        // --- Engine & rendering ---
        engine::Coordinator      _eng;            ///< ECS coordinator
        renderer::RaylibRenderer _raylibRenderer; ///< Renderer instance
        renderer::IRenderer&     _renderer;       ///< Active renderer reference

        engine::eventBus::EventBusPtr _clientBus; ///< Client event bus manager

    game::dlloader::DLLoader<game::core::IGame>          _loader;              ///< Dynamic game loader
    game::core::IGame*                                   _gamePtr = nullptr;   ///< Loaded game pointer
    // Note: _game reference removed to avoid dereferencing nullptr during construction.
        std::mutex                                           _playerInputsMutex;   ///< Mutex for player input state
        std::unordered_map<unsigned, game::core::InputState> _playerInputs;        ///< Player input states

        // --- API ---
        network::azure::AzureAPI _azureApi; ///< Azure API wrapper

        std::vector<network::azure::AzureServerClass> _availableServers; ///< List of available servers from Azure

        // --- Networking ---
        std::atomic<bool> _connectedFlag{false};

        unsigned         _id = 0;          ///< Server-assigned client ID
        int              _clientStage = 1; ///< Client game stage
        asio::io_context _io_context;      ///< ASIO context
        asioWrapper      _net;             ///< Network wrapper
        ClientProtocol   _proto;           ///< Client protocol handler
        udp::endpoint    _server_endpoint; ///< Server endpoint
        std::thread      _networkThread;

        // --- Player state ---
        enum class PlayerState
        {
            LEFT = 0,
            RIGHT,
            UP,
            DOWN,
            SHOOT,
            COUNT
        };
        std::array<bool, static_cast<size_t>(PlayerState::COUNT)> _playerState{};
    };
} // namespace client
