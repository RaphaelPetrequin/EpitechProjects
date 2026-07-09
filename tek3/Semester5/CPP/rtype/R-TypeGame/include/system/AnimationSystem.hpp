/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AnimationSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "game/core/Clock.hpp"

/**
 * Animation system: updates SpriteSheet frame based on elapsed time
 */
struct AnimationSystem : public engine::ASystem<AnimationSystem>
{
    engine::Coordinator* C;     // Reference to the coordinator
    game::core::Clock    clock; // Clock to manage animation timing

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit AnimationSystem(engine::Coordinator& ref)
        : C(&ref), clock()
    {
    }

    /**
     * Update implementation: updates SpriteSheet frames based on elapsed time
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        std::vector<engine::Entity> entitiesToClean;
        clock.update(dt);
        for (auto e : mEntities)
        {
            auto& s = C->GetComponent<game::component::SpriteSheet>(e);
            if (!s.playing)
            {
                continue;
            }
            bool shouldUpdate = clock.canUpdate(e, s.fps);
            if (!shouldUpdate)
            {
                continue;
            }
            s.frame += 1;
            if (s.destroyOnEnd && s.frame >= (s.cols * s.rows))
            {
                entitiesToClean.push_back(e);
                continue;
            }
            if (s.loop)
            {
                s.frame %= (s.cols * s.rows);
            }
            else
            {
                s.frame = std::min(s.frame, s.cols * s.rows - 1);
            }
        }

        for (auto e : entitiesToClean)
        {
            C->DestroyEntity(e);
        }
    }
};