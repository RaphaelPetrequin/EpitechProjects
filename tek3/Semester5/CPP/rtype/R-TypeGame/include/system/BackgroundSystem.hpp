/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"

/**
 * Background scrolling system: updates SpriteSheet ox based on fps
 */
struct BackgroundSystem : public engine::ASystem<BackgroundSystem>
{
    engine::Coordinator* C;

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit BackgroundSystem(engine::Coordinator& ref)
        : C(&ref)
    { }

    /**
     * Update implementation: updates SpriteSheet frames based on elapsed time
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        for (auto e : mEntities)
        {
            auto& bg = C->GetComponent<game::component::SpriteSheet>(e);

            bg.frame += static_cast<int>(bg.fps);

            if (bg.loop)
            {
                if (bg.frame >= bg.cols)
                {
                    bg.frame = 0;
                }
            }
            else
            {
                bg.frame = std::min(bg.frame, bg.imageW - 1);
            }
        }
    }
};
