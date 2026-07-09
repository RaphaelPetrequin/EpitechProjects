/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ShootSystemBlitzcrank
*/

#pragma once

/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ShootBlitzcrankSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "game/core/InputState.hpp"

#include <chrono>
#include <iostream>

/**
 * ShootBlitzcrankSystem: updates Velocity based on InputState
 */
struct ShootBlitzcrankSystem : public engine::ASystem<ShootBlitzcrankSystem>
{
    engine::Coordinator*         C;
    std::unordered_map<int, int> frame_counters;
    std::vector<int>             shooting_frames = {0, 2};

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit ShootBlitzcrankSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update implementation: updates Velocity based on InputState
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        for (auto e : mEntities)
        {
            auto sprite = C->GetComponent<game::component::SpriteSheet>(e);

            int spriteYSize   = sprite.imageH / sprite.rows;
            int eLastFrame    = frame_counters[e];
            frame_counters[e] = sprite.frame;
            if (sprite.frame != eLastFrame)
            {
                if (sprite.frame == 0)
                {
                    engine::Entity bullet          = C->CreateEntity();
                    auto&          blitzcrankCoord = C->GetComponent<game::component::Transform2D>(e);
                    C->AddComponent(bullet, game::component::Transform2D{blitzcrankCoord.x - 20.f, blitzcrankCoord.y - spriteYSize / 2, 0.f});
                    C->AddComponent(bullet, game::component::Velocity{-300.f, 0.f});
                    C->AddComponent(bullet, game::component::SpriteConfig{"assets/sprites/projectiles/bulletblitzcrank.cfg"});
                    C->AddComponent(bullet, game::component::EnemyBulletTag{});
                    C->AddComponent(bullet, game::component::BulletTag{});
                }
                if (sprite.frame == 2)
                {
                    engine::Entity bullet          = C->CreateEntity();
                    auto&          blitzcrankCoord = C->GetComponent<game::component::Transform2D>(e);
                    C->AddComponent(bullet, game::component::Transform2D{blitzcrankCoord.x - 20.f, blitzcrankCoord.y + spriteYSize / 2, 0.f});
                    C->AddComponent(bullet, game::component::Velocity{-300.f, 0.f});
                    C->AddComponent(bullet, game::component::SpriteConfig{"assets/sprites/projectiles/bulletblitzcrank.cfg"});
                    C->AddComponent(bullet, game::component::EnemyBulletTag{});
                    C->AddComponent(bullet, game::component::BulletTag{});
                }
            }
        }
    }
};