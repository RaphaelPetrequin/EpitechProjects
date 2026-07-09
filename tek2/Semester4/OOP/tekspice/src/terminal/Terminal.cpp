/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** Terminal.cpp
*/

#include "Terminal.hpp"
#include <csignal>

namespace terminal
{
    bool Terminal::_isRunning = true;

    Terminal::Terminal(nts::Circuit &circuit)
        : _PROMPT("> "), _circuit(circuit)
    {
        _tick = 0;
    }

    Terminal::~Terminal() {}

    void Terminal::run()
    {
        _circuit.computeOutput(_tick);
        while (true)
        {
            prompt();
            getInput();
            checkInput();
        }
    }

    void Terminal::prompt()
    {
        std::cout << _PROMPT;
    }

    void Terminal::getInput()
    {
        std::getline(std::cin, _input);
    }

    void Terminal::checkInput()
    {
        auto it = commandMap.find(_input);
        if (it != commandMap.end())
        {
            it->second();
        }
        else
        {
            interperter();
        }

        if (std::cin.eof())
        {
            exit(EXIT_SUCCESS);
        }
    }

    void Terminal::interperter()
    {
        size_t equalPos = _input.find('=');

        if (equalPos != std::string::npos)
        {
            std::string component = _input.substr(0, equalPos);
            std::string valueStr = _input.substr(equalPos + 1);

            try
            {
                if (valueStr == "U")
                {
                    if (!_circuit.setComponentValue(component, -1))
                    {
                        std::cerr << "Component " << component << " not found." << std::endl;
                        return;
                    }

                    return;
                }

                int value = std::stoi(valueStr);

                if (value != -1 && value != 0 && value != 1)
                {
                    std::cerr << "Wrong value." << std::endl;
                    return;
                }

                component.erase(0, component.find_first_not_of(" \t"));
                component.erase(component.find_last_not_of(" \t") + 1);

                if (component.empty())
                {
                    std::cerr << "Missing component name." << std::endl;
                    return;
                }

                if (!_circuit.setComponentValue(component, value))
                {
                    std::cerr << "Component " << component << " not found." << std::endl;
                    return;
                }
            }
            catch (const std::invalid_argument& e)
            {
                std::cerr << "Missing value." << std::endl;
            }
            catch (const std::out_of_range& e)
            {
                std::cerr << "Value out of range." << std::endl;
            }
        }
        else
        {
            if (std::cin.eof())
            {
                exit(EXIT_SUCCESS);
            }
            std::cerr << "Wrong command." << std::endl;
        }
    }

    void Terminal::exit(int status)
    {
        _Exit(status);
    }

    void Terminal::handleSignal(int)
    {
        _isRunning = false;
    }

    void Terminal::loop()
    {
        _isRunning = true;
        std::signal(SIGINT, Terminal::handleSignal);

        while (_isRunning)
        {
            simulate();
            display();
        }
    }

    void Terminal::display()
    {
        std::cout << "tick: " << _tick << std::endl;
        _circuit.display();
    }

    void Terminal::simulate()
    {
        _tick = _tick + 1;
        _circuit.simulate(_tick);
    }
}
