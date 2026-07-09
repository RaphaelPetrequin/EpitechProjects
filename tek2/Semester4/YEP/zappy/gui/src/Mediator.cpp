/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Mediator.cpp
*/

#include "Mediator.hpp"
#include "Interpreter.hpp"

/**
 * @brief Constructs a Mediator with the specified host and port.
 */
Mediator::Mediator(std::string host, int port)
    : _host(host), _port(port) {}

Mediator::~Mediator()
{
    _running = false;
    _queue.stop();
    if (_interpreterThread.joinable())
    {
        _interpreterThread.join();
    }
}

/**
 * @brief Runs the Mediator, initializing the interpreter and starting the network client.
 */
int Mediator::run()
{
    _interpreter = std::make_unique<Interpreter>(&_gameState);

    NetworkClient client(_host, _port);
    while (client.connectToServer() == false)
    {
        std::cerr << "Retrying in 1 sec" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    _running = true;
    _interpreterThread = std::thread(&Mediator::interpreterLoop, this);

    client.startReceiving([this](const std::string& msg) { _queue.push(msg); });

    Renderer renderer(&_gameState);
    renderer.run();

    _running = false;
    client.stop();
    _queue.stop();

    return 0;
}

/**
 * @brief The main loop for the interpreter, processing messages from the queue.
 */
void Mediator::interpreterLoop()
{
    while (_running)
    {
        auto msgOpt = _queue.pop();
        if (msgOpt)
        {
            _interpreter->handle(*msgOpt);
        }
    }
}