/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"

/**
 * Movement system: updates Transform2D based on Velocity
 */
struct MovementSystem : public engine::ASystem<MovementSystem>
{
    engine::Coordinator* C; // Reference to the coordinator

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit MovementSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update implementation: updates Transform2D based on Velocity
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        for (auto e : mEntities)
        {
            auto& t = C->GetComponent<game::component::Transform2D>(e);
            auto& v = C->GetComponent<game::component::Velocity>(e);
            t.x += v.vx * dt;
            t.y += v.vy * dt;
        }
    }
};
