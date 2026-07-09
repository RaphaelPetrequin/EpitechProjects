/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** UDP Server class with type-safe Flatbuffers message handling
*/

#pragma once

#include "asioWrapper/asioWrapper.hpp"
#include "azure/AzureAPI.hpp"
#include "engine/event/EnemySpawnEvent.hpp"
#include "engine/event/PlayerConnectionEvent.hpp"
#include "engine/event/TriPointEnemySpawnEvent.hpp"
#include "engine/event/ScoreUpdateEvent.hpp"
#include "engine/event/PowerUpSpawnEvent.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "flatbuffersWrapper/flatbuffersWrapper.hpp"
#include "game/core/IGame.hpp"
#include "game/dlloader/DlLoader.hpp"
#include "protocol/serverProtocol.hpp"
#include "renderer/IRenderer.hpp"
#include "renderer/RaylibRenderer.hpp"

#include <array>
#include <condition_variable>
#include <queue>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

using asio::ip::udp;

/// Maximum number of clients allowed
#define MAX_CLIENTS 4

#pragma region HelpersStructs

/**
 * @brief Hash function for udp::endpoint to use in unordered_map
 */
struct EndpointHash
{
    std::size_t operator()(const udp::endpoint& ep) const noexcept
    {
        return std::hash<std::string>{}(ep.address().to_string()) ^
               (std::hash<unsigned short>{}(ep.port()) << 1);
    }
};

/**
 * @brief Equality comparison for udp::endpoint
 */
struct EndpointEqual
{
    bool operator()(const udp::endpoint& lhs, const udp::endpoint& rhs) const noexcept
    {
        return lhs.address() == rhs.address() && lhs.port() == rhs.port();
    }
};

/**
 * @brief Represents a message received from a client
 */
struct Message
{
    std::vector<uint8_t> data;   ///< Raw serialized message data
    udp::endpoint        sender; ///< Sender endpoint
};

#pragma endregion
#pragma region ServerClass

/**
 * @brief UDP server that manages clients and dispatches Flatbuffers messages
 *
 * Handles client connections, disconnections, player actions (movement/shoot),
 * and uses a type-safe ServerProtocol for dispatching messages to handlers.
 * Worker threads process messages asynchronously.
 */
class Server
{
  public:
    struct PlayerInput
    {
        bool up    = false;
        bool down  = false;
        bool left  = false;
        bool right = false;
        bool shoot = false;
    };

    std::unordered_map<unsigned, PlayerInput> _playerInputs;
    std::mutex                                _playerInputsMutex;

    /**
     * @brief Construct a new Server instance
     *
     * Registers all Flatbuffers message handlers, starts asynchronous
     * receive loop, and spawns worker threads.
     *
     * @param io ASIO io_context for networking
     * @param port UDP port to bind
     */
    Server(asio::io_context& io, short port, std::string gamePath, int stage);

    /**
     * @brief Destroy the Server instance
     *
     * Stops worker threads, joins them, and cleans up resources.
     */
    ~Server();

    // Move constructor and assignment
    Server(Server&&)            = default;
    Server& operator=(Server&&) = default;

    // Delete copy constructor and assignment
    Server(const Server&)            = delete;
    Server& operator=(const Server&) = delete;

    void initHandlers();

    /**
     * @brief Run the server game loop
     * @param running Atomic flag used for graceful termination
     */
    void gameLoop(std::atomic<bool>& running);

    /**
     * @brief Add a new player to the game with the given client ID
     *
     * @param clientId ID of the client/player to add
     */
    void addPlayerToGame(unsigned clientId, int x = 100, int y = 300)
    {
        if (_gamePtr)
            _gamePtr->addPlayer(clientId, x, y);
    }

    /**
     * @brief Register the server to global and server event buses
     */
    void registerToBuses();

  private:
    // Network-related members
    asioWrapper                                                              _net;            ///< Network wrapper for UDP
    ServerProtocol                                                           _proto;          ///< Protocol handler with type-safe Flatbuffers dispatch
    std::unordered_map<udp::endpoint, unsigned, EndpointHash, EndpointEqual> _clients;        ///< Connected clients (endpoint -> client ID)
    unsigned                                                                 _last_id = 0;    ///< Last assigned client ID
    std::queue<unsigned>                                                     _free_ids;       ///< Queue of reusable client IDs
    std::mutex                                                               _queue_mutex;    ///< Mutex for synchronizing access to message queue
    std::condition_variable                                                  _queue_cv;       ///< Condition variable to wake worker threads
    std::queue<Message>                                                      _msg_queue;      ///< Incoming messages to be processed
    std::vector<std::thread>                                                 _workers;        ///< Worker threads processing messages
    bool                                                                     _running = true; ///< Flag indicating whether server is running

    // Bus-related members
    engine::eventBus::EventBusPtr                               _globalBus;
    engine::eventBus::EventBusPtr                               _serverBus;
    std::unordered_map<unsigned, engine::eventBus::EventBusPtr> _playerBuses; ///< Per-player event buses

    // Azure API client
    network::azure::AzureAPI _azureApi;

    // Azure API Data
    std::string _serverPublicIp;
    std::string _serverLocalIp;
    std::string _serverName;
    uint16_t    _serverPort;
    int         _maxPlayers = MAX_CLIENTS;
    int         _currentPlayers = 0;

    void registerAzureServer(short port);
    void updateAzureServerInfo();
    void removeAzureServer();


    // Game-related members
    engine::Coordinator                         _eng;
    renderer::RaylibRenderer                    _raylibRenderer;
    renderer::IRenderer&                        _renderer;
    std::string                                 _gamePath; ///< Path to the game files
    game::dlloader::DLLoader<game::core::IGame> _loader;   ///< Dynamic game loader
        game::core::IGame*                          _gamePtr = nullptr; ///< Loaded game pointer

        // Protect client map (endpoint -> id) from concurrent access between worker threads and main thread sends
        std::mutex                                   _clients_mutex;

    int _serverStage = 1;

#pragma endregion
    // -------------------- Handlers --------------------
#pragma region Handlers

    /**
     * @brief Handle a new client connection request
     *
     * Checks maximum number of clients and assigns a client ID.
     * Sends CAN_CONNECT or CANNOT_CONNECT message back to the client.
     *
     * @param payload Decoded WAITING_CONNECTION Flatbuffers table
     * @param clientId Assigned client ID (if any)
     * @param sender Client endpoint
     */
    void handleWaitingConnection(const Client_fbs::WAITING_CONNECTION* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle a client disconnection
     *
     * Removes the client from internal map and recycles the client ID.
     *
     * @param payload Decoded DISCONNECTION Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleDisconnection(const Client_fbs::DISCONNECTION* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle a full player state update
     *
     * Receives PLAYER_ALL_STATE message from a client and can be used
     * to update the server-side player state.
     *
     * @param payload Decoded PLAYER_ALL_STATE Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handlePlayerAllState(const Shared_fbs::PLAYER_ALL_STATE* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle player moving up
     *
     * @param payload Decoded UP Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleUp(const Shared_fbs::UP* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle player moving down
     *
     * @param payload Decoded DOWN Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleDown(const Shared_fbs::DOWN* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle player moving left
     *
     * @param payload Decoded LEFT Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleLeft(const Shared_fbs::LEFT* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle player moving right
     *
     * @param payload Decoded RIGHT Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleRight(const Shared_fbs::RIGHT* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle player shooting action
     *
     * @param payload Decoded SHOOT Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleShoot(const Shared_fbs::SHOOT* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Handle player changing scene
     *
     * @param payload Decoded SCENE Flatbuffers table
     * @param clientId Client ID
     * @param sender Client endpoint
     */
    void handleScene(const Shared_fbs::SCENE* payload, unsigned clientId, const udp::endpoint& sender);

    /**
     * @brief Start the asynchronous receive loop
     *
     * Receives UDP messages and pushes them into the message queue.
     */
    void startReceive();

    /**
     * @brief Worker thread main loop
     *
     * Waits for messages in the queue and dispatches them via handleMessage().
     */
    void workerLoop();

    /**
     * @brief Dispatch a message to the appropriate protocol handler
     *
     * @param msg Incoming message from a client
     */
    void handleMessage(const Message& msg);

#pragma endregion
    // -------------------- Sending Messages --------------------
#pragma region SendingMessages

    /**
     * @brief Send the positions of all existing players to a newly connected client
     * @param playerId ID of the newly connected player
     * @param x Initial X position of the new player
     * @param y Initial Y position of the new player
     */
    void sendNewPlayer(int playerId, int x, int y);

    /**
     * @brief Send the positions of all existing players to a newly connected client
     * @param newPlayerId ID of the newly connected player
     * @param sender Endpoint of the newly connected player
     */
    void sendExistingPlayers(int newPlayerId, const udp::endpoint& sender);

    /**
     * @brief Send an enemy creation message to a specific client or broadcast to all
     * @param enemyId Unique enemy ID
     * @param type Enemy type
     * @param x Initial X position
     * @param y Initial Y position
     * @param frequence Movement frequency
     * @param amplification Movement amplitude
     * @param phase Movement phase
     * @param movementType Type of movement pattern
     * @param clientId If non-zero, send only to this client ID; otherwise broadcast
     */
    void sendEnemyCreation(int enemyId, uint8_t type, int x, int y, float frequence, float amplification, float phase, uint8_t movementType, unsigned clientId = 0);

    /**
     * @brief Send a tri-point enemy creation message to a specific client or broadcast to all
     * @param enemyId Unique enemy ID
     * @param type Enemy type
     * @param spawnX Initial spawn X position
     * @param spawnY Initial spawn Y position
     * @param controlX Control point X position
     * @param controlY Control point Y position
     * @param targetX Target point X position
     * @param targetY Target point Y position
     * @param clientId If non-zero, send only to this client ID; otherwise broadcast
     */
    void sendTriPointEnemyCreation(int enemyId, uint8_t type, int spawnX, int spawnY, int controlX, int controlY, int targetX, int targetY, unsigned clientId = 0);

    /**
     * @brief Send a score update to all connected clients
     * @param score New score to send
     */
    void sendScoreUpdate(int score);

    /**
     * @brief Send a power-up spawn message to a specific client or broadcast to all
     * @param type Power-up type
     * @param x Initial X position
     * @param y Initial Y position
     * @param clientId If non-zero, send only to this client ID; otherwise broadcast
     */
    void sendPowerUpSpawn(int type, int x, int y, unsigned clientId = 0);

    /**
     * @brief Send a player movement update to all other clients
     *
     * @tparam T Flatbuffers message type (e.g. LEFT, RIGHT, UP, DOWN, SHOOT)
     * @param playerId ID of the player who moved
     * @param msg Decoded Flatbuffers message with movement state
     */
    template <typename T>
    void sendPlayerStates(int playerId, const T* msg)
    {
        if (!msg)
            return;

        for (const auto& [endpoint, id] : _clients)
        {
            if (id == playerId)
                continue;
            const udp::endpoint& sender = endpoint;
            // Send the same message type with the player's state
            _proto.send<T>(sender, playerId, msg->state());
        }
    }

    /**
     * @brief Send the positions of all players to all connected clients
     */
    void sendPlayerPositions()
    {
        std::lock_guard<std::mutex> lock(_clients_mutex);
        for (const auto& [_, clientId] : _clients)
        {
            auto [x, y] = _gamePtr ? _gamePtr->getPlayerPosition(clientId) : std::pair<int,int>{0,0};
            if (x > 0 && y > 0)
            {
                for (const auto& [sender, receiverId] : _clients)
                {
                    _proto.send<Shared_fbs::PLAYER_POSITIONS>(sender, receiverId, clientId, x, y);
                }
            }
        }
    }

}; // class Server

/**
 * @brief Template specialization for sending PLAYER_ALL_STATE messages
 * to all other clients
 * It's separated of the generic template because it has multiple fields and not a single "state" field
 * @param playerId ID of the player who sent the full state
 * @param msg Decoded PLAYER_ALL_STATE Flatbuffers message
 */
template <>
inline void Server::sendPlayerStates<Shared_fbs::PLAYER_ALL_STATE>(
    int playerId, const Shared_fbs::PLAYER_ALL_STATE* msg)
{
    if (!msg)
        return;

    std::lock_guard<std::mutex> lock(_clients_mutex);
    for (const auto& [endpoint, id] : _clients)
    {
        if (id == playerId)
            continue;
        const udp::endpoint& sender = endpoint;
        _proto.send<Shared_fbs::PLAYER_ALL_STATE>(
            sender, id,
            msg->up(), msg->down(),
            msg->left(), msg->right(),
            msg->shoot());
    }
}