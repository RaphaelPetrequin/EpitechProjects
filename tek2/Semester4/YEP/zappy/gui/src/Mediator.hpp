/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Mediator.hpp
*/

#pragma once

#include "GameState.hpp"
#include "NetworkClient.hpp"
#include "Renderer.hpp"
#include "SafeQueue.hpp"

#include <memory>
#include <string>
#include <thread>
#include <atomic>

class Interpreter;

/**
 * @brief The Mediator class that coordinates the game state, network communication, and rendering.
 */
class Mediator
{
    public:
        Mediator(std::string host, int port);
        ~Mediator();

        int run();

        GameState* getGameState() { return &_gameState; }
        SafeQueue<std::string>* getQueue() { return &_queue; }

    private:
        void interpreterLoop();

        std::unique_ptr<Interpreter> _interpreter;
        GameState _gameState;
        SafeQueue<std::string> _queue;
        std::string _host;
        int _port;
        std::thread _interpreterThread;
        std::atomic<bool> _running{false};
};