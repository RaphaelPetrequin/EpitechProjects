/*
** EPITECH PROJECT, 2025
** bs
** File description:
** lib2
*/

#include "src/RTypeGame.hpp"

#include <iostream>
#include <memory>

extern "C" game::core::IGame* createGame(engine::Coordinator& eng, renderer::IRenderer& r,
                                         std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses)
{
    return new RTypeGame(eng, r, knownBuses);
}

extern "C" void destroyGame(game::core::IGame* game)
{
    delete game;
}