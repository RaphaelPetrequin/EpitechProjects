/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Reception.cpp
*/

#include "Reception.hpp"
#include "Logger.hpp"

namespace Plazza
{
    Reception::Reception(float cookingTimeMultiplier, uint cooksPerKitchen, uint refillTime)
    {
        _cookingTimeMultiplier = cookingTimeMultiplier;
        _cooksPerKitchen = cooksPerKitchen;
        _refillTime = refillTime;
        _clock = 0;
        _kitchenCount = 0;
    }

    Reception::~Reception() {}

    void Reception::Prompt()
    {
        std::cout << "*ੈ✩‧₊˚༺☆༻*ੈ✩‧₊˚> " << std::flush;
    }

    /**
     * @brief Parses a user input string into a list of encoded pizza orders.
     *
     * This function takes a semicolon-separated string of pizza orders, where each order
     * consists of a pizza type, size, and quantity (e.g. "regina XXL x2; fantasia M x3").
     * It uses regex to extract valid orders and maps them to internal
     * `PizzaType` and `PizzaSize` enums. Each parsed pizza is encoded into a `uint16_t`
     * where the upper byte represents the type and the lower byte represents the size.
     *
     * If any order contains an invalid pizza type or size, a descriptive error message is printed.
     * If no valid orders are found in the input string, an error message is also printed.
     *
     * @param input  The input string containing pizza orders (e.g. "regina XXL x2; margarita M x3").
     * @param pizzas Reference to a vector where encoded pizza orders will be stored.
     */
    void Plazza::Reception::ParseInput(std::string input, std::vector<uint16_t> &pizzas)
    {
        /* Matches a single pizza order in the format: "<type> <size> x<quantity>"
           Example: "margarita XXL x2"

           Breakdown of the regex:
           The overall expression captures three groups:
             1. Pizza type
             2. Size
             3. Quantity

           (\w+)         → Matches the pizza type (word characters: letters, digits, underscore)
           \s+           → Matches one or more spaces
           (S|M|L|XL|XXL)→ Matches a valid pizza size (case-insensitive due to std::regex::icase)
           \s+           → Matches one or more spaces
           x(\d+)        → Matches 'x' followed by one or more digits (the quantity)
        */
        std::regex orderRegex(R"((\w+)\s+(S|M|L|XL|XXL)\s+x(\d+))", std::regex::icase);
        std::smatch match;

        std::map<std::string, Type::PizzaType> typeMap =
        {
            {"regina", Type::PizzaType::Regina},
            {"margarita", Type::PizzaType::Margarita},
            {"americana", Type::PizzaType::Americana},
            {"fantasia", Type::PizzaType::Fantasia},
            {"special", Type::PizzaType::Special}
        };
        std::map<std::string, Type::PizzaSize> sizeMap =
        {
            {"S", Type::PizzaSize::S}, {"M", Type::PizzaSize::M}, {"L", Type::PizzaSize::L},
            {"XL", Type::PizzaSize::XL}, {"XXL", Type::PizzaSize::XXL}
        };

        std::string::const_iterator it = input.cbegin();
        std::string::const_iterator end = input.cend();
        bool foundMatch = false;
        while (std::regex_search(it, end, match, orderRegex))
        {
            foundMatch = true;
            std::string typeStr = match[1];
            std::string sizeStr = match[2];
            int quantity = std::stoi(match[3]);

            std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
            std::transform(sizeStr.begin(), sizeStr.end(), sizeStr.begin(), ::toupper);
            if (typeMap.find(typeStr) == typeMap.end())
            {
                std::cerr << "Invalid pizza type: " << typeStr << "\n";
                it = match.suffix().first;
                while (it != end && (*it == ';' || isspace(*it))) ++it;
                continue;
            }
            if (sizeMap.find(sizeStr) == sizeMap.end())
            {
                std::cerr << "Invalid pizza size: " << sizeStr << "\n";
                it = match.suffix().first;
                while (it != end && (*it == ';' || isspace(*it))) ++it;
                continue;
            }

            Type::PizzaType type = typeMap[typeStr];
            Type::PizzaSize size = sizeMap[sizeStr];
            for (int i = 0; i < quantity; ++i)
            {
                uint16_t encoded = (type << 8) | size;
                pizzas.push_back(encoded);
            }
            it = match.suffix().first;
            while (it != end && (*it == ';' || isspace(*it))) ++it;
        }

        if (!foundMatch)
        {
            std::cerr << "Can not take your command: " << input << "\n";
        }
    }

    void Reception::HandleInput(std::string input, std::vector<uint16_t> &pizzas)
    {
        if (input == "exit")
        {
            _running = false;
            _exit(0);
        }

        if (input == "clear")
        {
            std::cout << "\033[2J\033[1;1H";
            return;
        }

        if (input == "status")
        {
            Type::Message msg{};
            std::memset(&msg, 0, sizeof(msg));
            Type::EncodedPizza ePizza;
            std::memset(&ePizza, 0, sizeof(ePizza));
            msg.type = 'M';
            msg.ePizza = ePizza;
            msg.content = "status";

            for (int id = 0; id < _kitchenPipes.size(); id++)
            {
                if (_kitchenPipes[id] != nullptr && _kitchenPipes[id]->getWriteFd() != -1)
                {
                    (*_kitchenPipes[id]) << msg;
                }
            }
            return;
        }

        ParseInput(input, pizzas);
    }

    int Reception::createKitchen()
    {
        static uint globalKitchenId = 0;
        int kitchenId = _kitchenCount++;
        uint assignedId = globalKitchenId++;

        std::string basePath = "/tmp/plazza_kitchen_" + std::to_string(assignedId);
        std::string toKitchenPath = basePath + "_to";
        std::string fromKitchenPath = basePath + "_from";

        // Create named pipes
        if (mkfifo(toKitchenPath.c_str(), 0666) == -1 && errno != EEXIST)
        {
            perror("mkfifo toKitchen");
            return -1;
        }
        if (mkfifo(fromKitchenPath.c_str(), 0666) == -1 && errno != EEXIST)
        {
            perror("mkfifo fromKitchen");
            return -1;
        }

        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork");
            return -1;
        }

        if (pid == 0)
        {
            // Child process: open named pipes and run kitchen
            Plazza::PipeIPC ipc(toKitchenPath, fromKitchenPath);
            Kitchen kitchen(assignedId, _cooksPerKitchen, _refillTime);
            kitchen.run(ipc);

            _exit(0);
        }
        else
        {
            // Parent process
            _kitchenPipes[kitchenId] = std::make_shared<Plazza::PipeIPC>(fromKitchenPath, toKitchenPath);
            _kitchenPIDs[kitchenId] = pid;

            return kitchenId;
        }
    }

    void Reception::sendPizzaToKitchen(uint16_t pizza)
    {
        int maxCapacity = _cooksPerKitchen * 2;
        int targetKitchen = -1;

        for (auto& [id, load] : _kitchenLoads)
        {
            if (load < maxCapacity)
            {
                targetKitchen = id;
                break;
            }
        }

        if (targetKitchen == -1)
        {
            targetKitchen = createKitchen();
            if (targetKitchen == -1)
            {
                std::cerr << "Failed to create kitchen" << "\n";
                return; // failed to fork
            }
        }

        Type::Message msg{};
        std::memset(&msg, 0, sizeof(msg));
        Type::EncodedPizza ePizza;
        std::memset(&ePizza, 0, sizeof(ePizza));
        ePizza = {pizza, _cookingTimeMultiplier};
        // _kitchenPipes[targetKitchen] << ePizza;
        msg.type = 'P';
        msg.ePizza = ePizza;
        (*_kitchenPipes[targetKitchen]) << msg;
        _kitchenLoads[targetKitchen]++;
    }

    void Reception::Run()
    {
        Prompt();

        // Start input thread
        std::thread inputThread([this]()
        {
            std::string line;
            while (_running)
            {
                if (!std::getline(std::cin, line))
                {
                    std::cout << "exit\n";
                    _running = false;
                    break;
                }
                {
                    std::lock_guard<std::mutex> lock(_inputMutex);
                    _inputQueue.push(line);
                }
                _inputCond.notify_one();
            }
        });

        std::vector<uint16_t> pizzas;

        while (_running)
        {
            for (auto it = _kitchenPipes.begin(); it != _kitchenPipes.end();)
            {
                if (it->second)
                {
                    int id = it->first; PipeIPC& pipe = *it->second;

                    std::optional<std::string> msg = pipe.tryReadMessage();

                    if (msg.has_value())
                    {
                        std::string value = msg.value();

                        if (value.find("done") != std::string::npos)
                        {
                            _kitchenLoads[id]--;
                            ++it;
                        }
                        else if (value.find("closing") != std::string::npos)
                        {
                            close(pipe.getWriteFd());
                            close(pipe.getReadFd());

                            if (_kitchenPIDs.find(id) != _kitchenPIDs.end())
                            {
                                waitpid(_kitchenPIDs[id], nullptr, 0); // Reap the child
                                _kitchenPIDs.erase(id);
                            }

                            _kitchenLoads.erase(id);
                            it = _kitchenPipes.erase(it); // Erase and advance
                        }
                        else
                        {
                            ++it;
                        }
                    }
                    else
                    {
                        ++it;
                    }
                }
                else
                {
                    ++it;
                }
            }

            // Check input queue
            {
                std::unique_lock<std::mutex> lock(_inputMutex);
                if (!_inputQueue.empty())
                {
                    std::string input = _inputQueue.front();
                    _inputQueue.pop();
                    lock.unlock();

                    pizzas.clear();
                    HandleInput(input, pizzas);

                    for (uint16_t pizza : pizzas)
                    {
                        sendPizzaToKitchen(pizza);
                    }

                    Prompt();
                }
            }

            // Short sleep to prevent CPU spinning
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        // Join input thread and shut down kitchens
        inputThread.join();

        for (auto& [id, pipe] : _kitchenPipes)
        {
            if (pipe)
            {
                if (pipe->getWriteFd() != -1) close(pipe->getWriteFd());
                if (pipe->getReadFd() != -1)  close(pipe->getReadFd());
            }
        }

        for (auto& [id, pid] : _kitchenPIDs)
        {
            waitpid(pid, nullptr, 0);
        }
    }
}
