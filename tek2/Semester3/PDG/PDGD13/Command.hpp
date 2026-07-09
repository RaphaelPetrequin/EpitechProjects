/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
**  Command.hpp
*/

#pragma once

#include <iostream>
#include <map>
#include <functional>
#include <stdexcept>

class Command
{
    public:
        class Error : public std::exception
        {
            private:
                std::string message;
            public:
                explicit Error(const std::string& msg) : message(msg) {}
                const char* what() const noexcept override
                {
                    return message.c_str();
                }
        };

    private:
        std::map<std::string, std::function<void()>> commands;

    public:
        void registerCommand(const std::string& name, const std::function<void()>& function);
        void executeCommand(const std::string& name);
};
