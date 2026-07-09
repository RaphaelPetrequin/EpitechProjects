/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BulletSystem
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

struct BulletSystem : public engine::ASystem<BulletSystem>
{
    engine::Coordinator* C;
    engine::SpatialGrid  spatialGrid;

    // Cache of previous positions to detect movement and update the spatial grid incrementally
    std::unordered_map<engine::Entity, game::component::Transform2D> lastPositions;
    std::unordered_set<engine::Entity>                               trackedEntities;

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit BulletSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update implementation: checks for bullet collisions and handles damage
     * @param dt Delta time since last update
     */
    void updateImpl(float /*dt*/)
    {
        buildSpatialGrid();

        std::vector<engine::Entity> toDestroyEntities;

        auto playerBulletEntities = C->GetEntitiesWithComponent<game::component::PlayerBulletTag>();
        auto enemyBulletEntities  = C->GetEntitiesWithComponent<game::component::EnemyBulletTag>();

        for (auto bullet : playerBulletEntities)
        {
            auto& bulletPos  = C->GetComponent<game::component::Transform2D>(bullet);
            auto* bulletSize = C->TryGetComponent<game::component::SpriteSheet>(bullet);
            auto* bulletTag  = C->TryGetComponent<game::component::PlayerBulletTag>(bullet);

            if (!bulletSize || !bulletTag)
                continue;

            auto nearbyEnemies = spatialGrid.getEntitiesInRange(bulletPos, 64.0f, 64.0f);

            for (auto enemy : nearbyEnemies)
            {
                if (!C->HasComponent<game::component::EnemyTag>(enemy))
                    continue;

                auto* enemyPos  = C->TryGetComponent<game::component::Transform2D>(enemy);
                auto* enemySize = C->TryGetComponent<game::component::SpriteSheet>(enemy);

                if (!enemyPos || !enemySize)
                    continue;

                if (engine::ComponentUtils::areColliding(&bulletPos, bulletSize, enemyPos, enemySize, 20.f, 10.f))
                {
                    float collisionX = (bulletPos.x + enemyPos->x) * 0.5f;
                    float collisionY = (bulletPos.y + enemyPos->y) * 0.5f;

                    int damage = static_cast<int>(bulletTag->type);
                    if (auto* health = C->TryGetComponent<game::component::Health>(enemy))
                    {
                        health->takeDamage(damage);
                    }
                    else
                    {
                        C->DestroyEntity(enemy);
                    }

                    ExplosionSystem::createExplosion(C, collisionX, collisionY, ExplosionSystem::EntityType::BULLET);
                    C->DestroyEntity(bullet);
                    break;
                }
            }
        }

        for (auto bullet : enemyBulletEntities)
        {
            auto& bulletPos = C->GetComponent<game::component::Transform2D>(bullet);

            auto nearbyEntities = spatialGrid.getEntitiesInRange(bulletPos, 64.0f, 64.0f);

            for (auto entity : nearbyEntities)
            {
                if (!C->HasComponent<game::component::PlayerTag>(entity))
                    continue;

                auto& playerPos = C->GetComponent<game::component::Transform2D>(entity);

                if (engine::ComponentUtils::areEntityColliding(*C, bullet, entity, 10.f, 10.f))
                {
                    float collisionX = (bulletPos.x + playerPos.x) * 0.5f;
                    float collisionY = (bulletPos.y + playerPos.y) * 0.5f;

                    auto& playerTag = C->GetComponent<game::component::PlayerTag>(entity);
                    if (auto* health = C->TryGetComponent<game::component::Health>(entity))
                    {
                        health->takeDamage(1);
                        std::cout << "Player health: " << health->currentHealth << std::endl;
                    }
                    else
                    {
                        std::cout << "Player hit!" << std::endl;
                    }
                    ExplosionSystem::createExplosion(C, collisionX, collisionY, ExplosionSystem::EntityType::BULLET);
                    toDestroyEntities.push_back(bullet);
                    break;
                }
            }
        }

        for (auto e : toDestroyEntities)
        {
            C->DestroyEntity(e);
        }
    }

    /**
     * Incrementally update the spatial grid by considering only entities that moved since the last frame.
     * This keeps the grid in sync while avoiding a full rebuild.
     */
    void updateSpatialGrid()
    {
        auto enemies = C->GetEntitiesWithComponent<game::component::EnemyTag>();
        auto players = C->GetEntitiesWithComponent<game::component::PlayerTag>();

        // Combine all entities that should be tracked
        std::vector<engine::Entity> allEntities;
        allEntities.insert(allEntities.end(), enemies.begin(), enemies.end());
        allEntities.insert(allEntities.end(), players.begin(), players.end());

        for (auto entity : allEntities)
        {
            auto* currentPos = C->TryGetComponent<game::component::Transform2D>(entity);
            if (!currentPos)
                continue;

            auto it = lastPositions.find(entity);

            // New entity or entity that moved beyond the threshold
            if (it == lastPositions.end() ||
                std::abs(it->second.x - currentPos->x) > 1.0f ||
                std::abs(it->second.y - currentPos->y) > 1.0f)
            {
                // Remove the entity from the old grid cell if present
                if (it != lastPositions.end())
                {
                    spatialGrid.removeEntity(entity, it->second);
                }

                // Insert at the new position
                spatialGrid.addEntity(entity, *currentPos);
                lastPositions[entity] = *currentPos;
                trackedEntities.insert(entity);
            }
        }

        // Remove entities that were destroyed
        cleanupDestroyedEntities(allEntities);
    }

  private:
    /**
     * Rebuild the spatial grid with all entities
     */
    void buildSpatialGrid()
    {
        spatialGrid.clear();

        auto enemies = C->GetEntitiesWithComponent<game::component::EnemyTag>();
        for (auto enemy : enemies)
        {
            if (auto* pos = C->TryGetComponent<game::component::Transform2D>(enemy))
            {
                spatialGrid.addEntity(enemy, *pos);
            }
        }

        auto players = C->GetEntitiesWithComponent<game::component::PlayerTag>();
        for (auto player : players)
        {
            if (auto* pos = C->TryGetComponent<game::component::Transform2D>(player))
            {
                spatialGrid.addEntity(player, *pos);
            }
        }
    }

    /**
     * Remove entities from the spatial grid that are no longer present in the world.
     * @param currentEntities List of entities that are still alive this frame
     */
    void cleanupDestroyedEntities(const std::vector<engine::Entity>& currentEntities)
    {
        std::unordered_set<engine::Entity> currentSet(currentEntities.begin(), currentEntities.end());

        for (auto it = trackedEntities.begin(); it != trackedEntities.end();)
        {
            if (currentSet.find(*it) == currentSet.end())
            {
                // Entity destroyed, remove it from the grid
                auto posIt = lastPositions.find(*it);
                if (posIt != lastPositions.end())
                {
                    spatialGrid.removeEntity(*it, posIt->second);
                    lastPositions.erase(posIt);
                }
                it = trackedEntities.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }
};
