/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** main
*/

#include "snake/SnakeGame.hpp"

#include <memory>
#include <unordered_map>

extern "C" game::core::IGame* createGame(
    engine::Coordinator&                                                         eng,
    renderer::IRenderer&                                                         renderer,
    std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses)
{
    return new snake::SnakeGame(eng, renderer, knownBuses);
}

extern "C" void destroyGame(game::core::IGame* game)
{
    delete game;
}
