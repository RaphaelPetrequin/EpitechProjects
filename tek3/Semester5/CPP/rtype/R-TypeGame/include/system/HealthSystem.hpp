/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** HealthSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "engine/event/PowerUpSpawnEvent.hpp"
#include "system/ExplosionSystem.hpp"
#include "system/ScoreSystem.hpp"
#include "system/PowerUpSystem.hpp"

#include <random>
#include <iostream>
#include <vector>

/**
 * Health system: manages entity health and destroys entities when they die
 */
struct HealthSystem : public engine::ASystem<HealthSystem>
{
    engine::Coordinator* C; // Reference to the coordinator

    engine::eventBus::EventBusPtr serverEventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS);

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit HealthSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update implementation: checks entity health and handles deaths
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        std::vector<engine::Entity> entitiesToDestroy;

        // Check all entities with health
        for (auto entity : mEntities)
        {
            auto& health = C->GetComponent<game::component::Health>(entity);
            // Check if entity should die
            if (health.isDead())
            {
                if (C->HasComponent<game::component::EnemyTag>(entity))
                {
                    ScoreSystem::addScoreForEnemyKill(C, entity);
                    auto transform = C->GetComponent<game::component::Transform2D>(entity);
                    #ifdef SERVER_MODE // Spawn power-up on enemy death only on server
                        maybeSpawnPowerUp(transform.x, transform.y);
                    #endif
                }

                auto transform = C->GetComponent<game::component::Transform2D>(entity);

                ExplosionSystem::EntityType explosionType = ExplosionSystem::EntityType::ENEMY;

                if (C->HasComponent<game::component::BossTag>(entity))
                {
                    explosionType = ExplosionSystem::EntityType::BOSS;
                }

                ExplosionSystem::createExplosion(C, transform.x, transform.y, explosionType);
                entitiesToDestroy.push_back(entity);
            }
        }

        // Destroy all dead entities
        for (auto entity : entitiesToDestroy)
        {
            C->DestroyEntity(entity);
        }
    }

  private:
    // Optional: Log entity death for debugging
    void logEntityDeath(engine::Entity entity) const
    {
        std::string entityType = "Unknown";

        if (C->HasComponent<game::component::EnemyTag>(entity))
        {
            entityType = "Enemy";
        }
        else if (C->HasComponent<game::component::PlayerTag>(entity))
        {
            entityType = "Player";
        }

        std::cout << "HealthSystem: " << entityType << " entity died" << std::endl;
    }

    void maybeSpawnPowerUp(float x, float y)
    {
        int intX = static_cast<int>(x);
        int intY = static_cast<int>(y);
        static std::random_device rd;
        static std::mt19937       gen(rd());

        std::uniform_int_distribution<int> dropChance(1, 5);
        if (dropChance(gen) != 1)
        {
            return;
        }

        std::uniform_int_distribution<int> typeDist(0, 1);
        bool                               spawnSpeed = typeDist(gen) == 0;

        PowerUpSystem::spawnPowerUp(C, spawnSpeed ? 0 : 1, intX, intY);

        std::cout << "PowerUp spawned at (" << x << ", " << y << "), type: "
                  << (spawnSpeed ? "SPEED_BOOST" : "DOUBLE_SHOT") << std::endl;
        serverEventBus->publish<engine::event::PowerUpSpawnEvent>(engine::event::PowerUpSpawnEvent{
            spawnSpeed ? 0 : 1,
            intX,
            intY});
    }
};
