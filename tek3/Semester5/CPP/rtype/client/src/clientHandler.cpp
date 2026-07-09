/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** clientHandler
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
    void Client::initHandlers()
    {
        using Msg = Server_fbs::Message;

        _proto.registerDecodedHandler<Msg, Server_fbs::CAN_CONNECT>(
            [this](const Server_fbs::CAN_CONNECT* msg, unsigned id, const udp::endpoint& sender) {
                handleCanConnect(msg, id, sender);
            },
            &Msg::payload_as_Server_fbs_CAN_CONNECT);

        _proto.registerDecodedHandler<Msg, Server_fbs::CANNOT_CONNECT>(
            [this](const Server_fbs::CANNOT_CONNECT* msg, unsigned id, const udp::endpoint& sender) {
                handleCannotConnect(msg, id, sender);
            },
            &Msg::payload_as_Server_fbs_CANNOT_CONNECT);

        _proto.registerDecodedHandler<Msg, Shared_fbs::CALLBACK>(
            [this](const Shared_fbs::CALLBACK* msg, unsigned id, const udp::endpoint& sender) {
                handleCallback(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_CALLBACK);

        _proto.registerDecodedHandler<Msg, Shared_fbs::PLAYER_POSITIONS>(
            [this](const Shared_fbs::PLAYER_POSITIONS* msg, unsigned id, const udp::endpoint& sender) {
                handlePlayerPositions(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_PLAYER_POSITIONS);

        _proto.registerDecodedHandler<Msg, Shared_fbs::PLAYER_ALL_STATE>(
            [this](const Shared_fbs::PLAYER_ALL_STATE* msg, unsigned id, const udp::endpoint& sender) {
                handlePlayerAllState(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_PLAYER_ALL_STATE);

        _proto.registerDecodedHandler<Msg, Shared_fbs::UP>(
            [this](const Shared_fbs::UP* msg, unsigned id, const udp::endpoint& sender) {
                handleUp(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_UP);

        _proto.registerDecodedHandler<Msg, Shared_fbs::DOWN>(
            [this](const Shared_fbs::DOWN* msg, unsigned id, const udp::endpoint& sender) {
                handleDown(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_DOWN);

        _proto.registerDecodedHandler<Msg, Shared_fbs::LEFT>(
            [this](const Shared_fbs::LEFT* msg, unsigned id, const udp::endpoint& sender) {
                handleLeft(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_LEFT);

        _proto.registerDecodedHandler<Msg, Shared_fbs::RIGHT>(
            [this](const Shared_fbs::RIGHT* msg, unsigned id, const udp::endpoint& sender) {
                handleRight(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_RIGHT);

        _proto.registerDecodedHandler<Msg, Shared_fbs::SHOOT>(
            [this](const Shared_fbs::SHOOT* msg, unsigned id, const udp::endpoint& sender) {
                handleShoot(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_SHOOT);

        _proto.registerDecodedHandler<Msg, Shared_fbs::ENEMY_STATE>(
            [this](const Shared_fbs::ENEMY_STATE* msg, unsigned id, const udp::endpoint& sender) {
                handleEnemyState(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_ENEMY_STATE);

        _proto.registerDecodedHandler<Msg, Shared_fbs::TRI_POINT_ENEMY>(
            [this](const Shared_fbs::TRI_POINT_ENEMY* msg, unsigned id, const udp::endpoint& sender) {
                handleTriPointEnemy(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_TRI_POINT_ENEMY);

        _proto.registerDecodedHandler<Msg, Shared_fbs::GAME_SCORE>(
            [this](const Shared_fbs::GAME_SCORE* msg, unsigned id, const udp::endpoint& sender) {
                handleGameScore(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_GAME_SCORE);

        _proto.registerDecodedHandler<Msg, Shared_fbs::POWER_UP>(
            [this](const Shared_fbs::POWER_UP* msg, unsigned id, const udp::endpoint& sender) {
                handlePowerUp(msg, id, sender);
            },
            &Msg::payload_as_Shared_fbs_POWER_UP);
    }

#pragma region Handlers

    void Client::handleCanConnect(const Server_fbs::CAN_CONNECT* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        if (msg->state() == 1)
        {
            _id            = clientId;
            _connectedFlag = true;
            _clientStage   = msg->stage();
            std::cout << "[CLIENT] Connected to server with client ID=" << _id << std::endl;
        }
    }

    void Client::handleCannotConnect(const Server_fbs::CANNOT_CONNECT* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        if (msg->state() == 1)
        {
            _connectedFlag = false;
            std::cerr << "[CLIENT] Server refused connection.\n";
        }
    }

    void Client::handleCallback(const Shared_fbs::CALLBACK* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        if (msg->state() == 0)
            std::cout << "[CLIENT] Server error KO.\n";
        else
            std::cout << "[CLIENT] Server OK.\n";
    }

    void Client::handlePlayerPositions(const Shared_fbs::PLAYER_POSITIONS* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::cout << "[SERVER] Player position update: ID=" << msg->player_id()
                  << " X=" << msg->x() << " Y=" << msg->y() << std::endl;

        if (_gamePtr)
            _gamePtr->setPlayerPosition(msg->player_id(), msg->x(), msg->y());
    }

    void Client::handlePlayerAllState(const Shared_fbs::PLAYER_ALL_STATE* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::lock_guard<std::mutex> lock(_playerInputsMutex);
        auto&                       state = _playerInputs[clientId];
        state.up                          = msg->up();
        state.down                        = msg->down();
        state.left                        = msg->left();
        state.right                       = msg->right();
        state.shoot                       = msg->shoot();

        std::cout << "[Player " << clientId << "] sent full input state\n";
    }

    void Client::handleUp(const Shared_fbs::UP* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::lock_guard<std::mutex> lock(_playerInputsMutex);
        auto&                       state = _playerInputs[clientId];
        state.up                          = msg->state();
        std::string s                     = msg->state() ? "started moving UP" : "stopped moving UP";
        std::cout << "[Player " << clientId << "] " << s << std::endl;
    }

    void Client::handleDown(const Shared_fbs::DOWN* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::lock_guard<std::mutex> lock(_playerInputsMutex);
        auto&                       state = _playerInputs[clientId];
        state.down                        = msg->state();
        std::string s                     = msg->state() ? "started moving DOWN" : "stopped moving DOWN";
        std::cout << "[Player " << clientId << "] " << s << std::endl;
    }

    void Client::handleLeft(const Shared_fbs::LEFT* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::lock_guard<std::mutex> lock(_playerInputsMutex);
        auto&                       state = _playerInputs[clientId];
        state.left                        = msg->state();
        std::string s                     = msg->state() ? "started moving LEFT" : "stopped moving LEFT";
        std::cout << "[Player " << clientId << "] " << s << std::endl;
    }

    void Client::handleRight(const Shared_fbs::RIGHT* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::lock_guard<std::mutex> lock(_playerInputsMutex);
        auto&                       state = _playerInputs[clientId];
        state.right                       = msg->state();
        std::string s                     = msg->state() ? "started moving RIGHT" : "stopped moving RIGHT";
        std::cout << "[Player " << clientId << "] " << s << std::endl;
    }

    void Client::handleShoot(const Shared_fbs::SHOOT* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::lock_guard<std::mutex> lock(_playerInputsMutex);
        auto&                       state = _playerInputs[clientId];
        state.shoot                       = msg->state();
        std::string s                     = msg->state() ? "started SHOOT" : "stopped SHOOT";
        std::cout << "[Player " << clientId << "] " << s << std::endl;
    }

    void Client::handleEnemyState(const Shared_fbs::ENEMY_STATE* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::cout << "[SERVER] Enemy update: id=" << msg->id()
                  << " type=" << msg->type()
                  << " x=" << msg->x()
                  << " y=" << msg->y()
                  << " freq=" << msg->frequency()
                  << " amp=" << msg->amplitude()
                  << " phase=" << msg->phase()
                  << " moveType=" << msg->movement_type()
                  << std::endl;

        if (_gamePtr)
            _gamePtr->addEnemy(msg->id(), msg->type(), msg->x(), msg->y(),
                               msg->frequency(), msg->amplitude(),
                               msg->phase(), msg->movement_type());
    }

    void Client::handleTriPointEnemy(const Shared_fbs::TRI_POINT_ENEMY* msg, unsigned clientId, const udp::endpoint& sender)
    {
        std::cout << "TriPoint Enemy id: " << msg->id()
                  << " spawn x: " << msg->originx()
                  << " spawn y: " << msg->originy()
                  << " control x: " << msg->point1x()
                  << " control y: " << msg->point1y()
                  << " target x: " << msg->point2x()
                  << " target y: " << msg->point2y()
                  << std::endl;

        if (_gamePtr)
            _gamePtr->addTriPointEnemy(
                msg->id(),
                2, // type 2 for TriPointEnemy
                msg->originx(),
                msg->originy(),
                msg->point1x(),
                msg->point1y(),
                msg->point2x(),
                msg->point2y());
    }

    void Client::handleGameScore(const Shared_fbs::GAME_SCORE* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::cout << "[SERVER] Game score update: score=" << msg->score() << std::endl;

        if (_gamePtr)
            _gamePtr->setSceneScore(msg->score());
    }

    void Client::handlePowerUp(const Shared_fbs::POWER_UP* msg, unsigned clientId, const udp::endpoint& sender)
    {
        if (!msg)
            return;

        std::cout << "[SERVER] Power-Up spawn:"
                  << " type=" << msg->type()
                  << " x=" << msg->x()
                  << " y=" << msg->y()
                  << std::endl;

        if (_gamePtr)
            _gamePtr->addPowerUp(msg->type(), msg->x(), msg->y());
    }
} // namespace client