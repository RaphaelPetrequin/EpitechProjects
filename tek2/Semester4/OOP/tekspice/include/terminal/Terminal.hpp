/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** Terminal.hpp
*/

#pragma once

#include <iostream>
#include <unordered_map>
#include <functional>
#include "Circuit.hpp"

namespace terminal
{
    class Terminal
    {
        private:
            const std::string _PROMPT;
            std::string _input;
            std::size_t _tick;
            static bool _isRunning;
            nts::Circuit &_circuit;
            std::unordered_map<std::string, std::function<void()>> commandMap =
            {
                {"exit", [this]() { exit(EXIT_SUCCESS); }},
                {"display", [this]() { display(); }},
                {"simulate", [this]() { simulate(); }},
                {"loop", [this]() { loop(); }}
            };

            void prompt();
            void getInput();
            void checkInput();
            void interperter();

            void exit(int status);
            void display();
            void simulate();
            void loop();
            static void handleSignal(int);

        public:
            Terminal(nts::Circuit &circuit);
            ~Terminal();

            void run();
    };
}
