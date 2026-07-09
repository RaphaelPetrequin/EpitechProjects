/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BossBulletSystem
*/

#pragma once

#include "SpatialGrid.hpp"
#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/ComponentUtils.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "system/ExplosionSystem.hpp"
#include "system/HealthSystem.hpp"

#include <iostream>

struct BossBulletSystem : public engine::ASystem<BossBulletSystem>
{
    engine::Coordinator* C;

    // Cache of previous positions to detect movement and update the spatial grid incrementally
    std::unordered_map<engine::Entity, game::component::Transform2D> lastPositions;
    std::unordered_set<engine::Entity>                               trackedEntities;

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit BossBulletSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update implementation: checks for bullet collisions and handles damage
     * @param dt Delta time since last update
     */
    void updateImpl(float /*dt*/)
    {
        std::vector<engine::Entity> toDestroyEntities;

        auto playerEntities = C->GetEntitiesWithComponent<game::component::PlayerTag>();
        auto spinnningEntities = C->GetEntitiesWithComponent<game::component::EnemySpinningTag>();

        for (auto spinner : spinnningEntities)
        {
            auto& spinnerPos  = C->GetComponent<game::component::Transform2D>(spinner);
            auto* spinnerSize = C->TryGetComponent<game::component::SpriteSheet>(spinner);
            auto* spinnerTag  = C->TryGetComponent<game::component::EnemySpinningTag>(spinner);

            if (!spinnerSize || !spinnerTag)
                continue;

            for (auto player : playerEntities)
            {
                auto* playerPos  = C->TryGetComponent<game::component::Transform2D>(player);
                auto* playerSize = C->TryGetComponent<game::component::SpriteSheet>(player);

                if (!playerPos || !playerSize)
                    continue;

                if (engine::ComponentUtils::areColliding(&spinnerPos, spinnerSize, playerPos, playerSize, 20.f, 10.f))
                {
                    float collisionX = (spinnerPos.x + playerPos->x) * 0.5f;
                    float collisionY = (spinnerPos.y + playerPos->y) * 0.5f;

                    if (auto* health = C->TryGetComponent<game::component::Health>(player))
                    {
                        health->takeDamage(1);
                    }
                    else
                    {
                        C->DestroyEntity(player);
                    }

                    ExplosionSystem::createExplosion(C, collisionX, collisionY, ExplosionSystem::EntityType::BULLET);
                    C->DestroyEntity(spinner);
                    break;
                }
            }
        }
        for (auto e : toDestroyEntities)
        {
            C->DestroyEntity(e);
        }
    }
};
