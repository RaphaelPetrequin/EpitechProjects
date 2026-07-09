/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Kitchen
*/

#include "Kitchen.hpp"
#include "Logger.hpp"

namespace Plazza
{
    #define MAX_INGREDIENT 5

    Kitchen::Kitchen(uint id, uint cookPerKitchen, uint refillTime)
        : _id(id), _cookPerKitchen(cookPerKitchen), _refillTime(refillTime), _running(true), _activeCooks(0)
    {
        std::ostringstream log;
        log << "Kitchen " << _id << " opened.";
        Logger::Log(log.str());

        for (int i = Type::Dough; i < Type::Undefined; i++)
        {
            _fridge.push_back(5);
        }

        for (uint i = 0; i < _cookPerKitchen; ++i)
        {
            _cookThreads.emplace_back(&Kitchen::cookWorker, this, i);
        }
    }

    Kitchen::~Kitchen()
    {
        for (auto& thread : _cookThreads)
        {
            if (thread.joinable()) thread.join();
        }
    }

    void Kitchen::run(PipeIPC& ipc)
    {
        using namespace std::chrono;
        auto lastRefill = steady_clock::now();
        _lastAllIdleCheck = std::chrono::steady_clock::now();

        int read_fd = ipc.getReadFd();
        _writeFd = ipc.getWriteFd();  // save writeFd for later cook threads

        while (true)
        {
            fd_set readfds;
            FD_ZERO(&readfds);
            FD_SET(read_fd, &readfds);

            timeval timeout = {1, 0};  // 1 second timeout

            int ret = select(read_fd + 1, &readfds, nullptr, nullptr, &timeout);
            if (ret == -1)
            {
                perror("select");
                break;
            }

            auto now = steady_clock::now();

            if (duration_cast<milliseconds>(now - lastRefill).count() >= _refillTime)
            {
                bool refilled = false;
                {
                    ScopedLock lock(_fridgeMutex);
                    for (int &ingredient : _fridge)
                    {
                        if (ingredient < MAX_INGREDIENT)
                        {
                            ++ingredient;
                            refilled = true;
                        }
                    }
                }
                if (refilled)
                {
                    std::ostringstream log;
                    log << "Kitchen " << _id << " fridge refilled";
                    Logger::Log(log.str());
                    lastRefill = now;
                }
            }

            if (_activeCooks == 0)
            {
                if (duration_cast<seconds>(now - _lastAllIdleCheck).count() >= 5)
                {
                    std::ostringstream log;
                    log << "Kitchen " << _id << " closing due to inactivity";
                    Logger::Log(log.str());

                    _running = false;
                    _pizzaQueue.shutdown();

                    std::string closingMsg = "closing\n";
                    ssize_t bytesWritten = write(_writeFd, closingMsg.c_str(), closingMsg.size());
                    if (bytesWritten != static_cast<ssize_t>(closingMsg.size()))
                    {
                        std::cerr << "Kitchen write error: " << std::strerror(errno) << "\n";
                    }
                    break;
                }
            }
            else
            {
                _lastAllIdleCheck = now;
            }

            // if (duration_cast<milliseconds>(now - lastRefill).count() >= _refillTime)
            // {
            //     {
            //         ScopedLock lock(_fridgeMutex);
            //         for (int &ingredient : _fridge)
            //         {
            //             ++ingredient;
            //         }
            //     }

            //     std::cout << "Kitchen [" << getpid() << "] fridge refilled\n";
            //     lastRefill = now;
            // }

            if (FD_ISSET(read_fd, &readfds))
            {
                Type::Message message;
                ipc >> message;

                if (message.type == 'M' && !message.content.empty())
                {
                    if (message.content == "status")
                    {
                        std::ostringstream status;
                        status << "Kitchen " << _id <<" : status: " << _cookThreads.size() << " cook(s), ingredients: [";
                        {
                            ScopedLock lock(_fridgeMutex);
                            for (size_t i = 0; i < _fridge.size(); ++i)
                            {
                                status << _fridge[i];
                                if (i + 1 != _fridge.size()) status << ", ";
                            }
                        }
                        status << "]";
                        Logger::Log(status.str());
                    }
                }
                else if (message.type == 'P')
                {
                    Type::EncodedPizza ePizza;
                    try
                    {
                        ePizza = message.ePizza;
                    }
                    catch (const std::runtime_error& e)
                    {
                        std::ostringstream log;
                        log << "Kitchen " << _id << " shutting down (EOF)";
                        Logger::Log(log.str());
                        _running = false;
                        _pizzaQueue.shutdown();
                        break;
                    }
                    _pizzaQueue.push(ePizza);
                }
            }
        }

        for (std::thread &thread : _cookThreads)
        {
            if (thread.joinable())
            {
                thread.join();
            }
        }
    }

    void Kitchen::cookWorker(int id)
    {
        std::optional<Type::EncodedPizza> activePizza;
        std::optional<Type::EncodedPizza> pendingPizza;
        static bool _hasEnoughIngredients = true;

        while (_running)
        {
            if (!activePizza.has_value())
            {
                Type::EncodedPizza pizza;
                if (_pizzaQueue.tryPop(pizza))
                {
                    activePizza = pizza;
                }
                else
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    continue;
                }
            }

            if (!pendingPizza.has_value())
            {
                Type::EncodedPizza pizza;
                if (_pizzaQueue.tryPop(pizza))
                {
                    pendingPizza = pizza;
                }
            }

            if (activePizza.has_value())
            {
                _activeCooks++;

                std::unique_ptr<Plazza::IPizza> pizza = PizzaFactory::fromEncoded(
                    activePizza->code,
                    activePizza->multiplier
                );

                {
                    ScopedLock lock(_fridgeMutex);
                    if (!pizza->Cook(_fridge, id, _id))
                    {
                        if (_hasEnoughIngredients)
                        {
                            std::ostringstream log;
                            log << "Kitchen " << _id << " : " "Cook " << id << " failed to cook pizza: not enough ingredients";
                            Logger::Log(log.str());
                        }
                        _hasEnoughIngredients = false;

                        // Requeue and try later
                        _pizzaQueue.push(*activePizza);
                        activePizza.reset();
                        _activeCooks--;
                        continue;
                    }
                }

                auto [type, size] = PizzaFactory::decode(activePizza->code);

                std::string doneMsg = Type::to_string(type) + " done\n";
                ssize_t bytesWritten = write(_writeFd, doneMsg.c_str(), doneMsg.size());
                _hasEnoughIngredients = true;

                if (bytesWritten != static_cast<ssize_t>(doneMsg.size()))
                {
                    std::cerr << "Kitchen write error: " << std::strerror(errno) << "\n";
                }

                activePizza = pendingPizza;
                pendingPizza.reset();

                _activeCooks--;
            }
        }
    }

    void Kitchen::status(void)
    {
        Logger::Log("Kitchen Status");
    }
}
