/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
**  Command.cpp
*/

#include "Command.hpp"

void Command::registerCommand(const std::string& name, const std::function<void()>& function)
{
    if (commands.find(name) != commands.end())
    {
        throw Error("Already registered command");
    }
    commands[name] = function;
}

void Command::executeCommand(const std::string& name)
{
    auto it = commands.find(name);
    if (it == commands.end())
    {
        throw Error("Unknow command");
    }
    it->second();
}
