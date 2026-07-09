/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeInputSystem
*/

#pragma once
#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "game/core/InputState.hpp"
#include "snake/component/Components.hpp"

struct SnakeInputSystem : public engine::ASystem<SnakeInputSystem>
{
    engine::Coordinator*                                      C;
    std::unordered_map<unsigned, snake::component::Direction> pendingDirs;

    explicit SnakeInputSystem(engine::Coordinator& ref)
        : C(&ref)
    { }

    void updateWithLog(float /*dt*/, const std::unordered_map<unsigned, game::core::InputState>& inputs)
    {
        for (const auto& [id, input] : inputs)
        {
            for (auto entity : mEntities)
            {
                auto& meta = C->GetComponent<snake::component::SnakeMetadata>(entity);
                if (!meta.isHead)
                    continue;

                if (pendingDirs.find(id) == pendingDirs.end())
                    pendingDirs[id] = meta.pendingDirection;

                auto& dir = pendingDirs[id];

                if (input.up && dir != snake::component::Direction::Down)
                    dir = snake::component::Direction::Up;
                if (input.down && dir != snake::component::Direction::Up)
                    dir = snake::component::Direction::Down;
                if (input.left && dir != snake::component::Direction::Right)
                    dir = snake::component::Direction::Left;
                if (input.right && dir != snake::component::Direction::Left)
                    dir = snake::component::Direction::Right;

                meta.pendingDirection = dir;
            }
        }
    }

    snake::component::Direction getPendingDirection(unsigned clientId)
    {
        return pendingDirs[clientId];
    }
};
