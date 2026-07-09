/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** onPlayerConnected
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "engine/event/EnemySpawnEvent.hpp"
#include "engine/event/PowerUpSpawnEvent.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "game/component/IComponents.hpp"

namespace onEventTrigger
{
    /**
     * Send all the game state to the newly connected player.
     * Use the playerId to create a unique event bus for this player
     * and send the current state of all relevant entities to that bus.
     * @param playerId ID of the connected player
     * @param coordinator Reference to the engine coordinator
     */
    static void onPlayerConnected(int playerId, engine::Coordinator& coordinator)
    {
        engine::eventBus::EventBusPtr eventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS + "_PLAYER" + std::to_string(playerId));

        // Iterate over all entities with BlitzcrankTag and send their state
        for (auto entity : coordinator.GetEntitiesWithComponent<game::component::EnemyBlitzcrankTag>())
        {
            auto& transform        = coordinator.GetComponent<game::component::Transform2D>(entity);
            auto& tailoredMovement = coordinator.GetComponent<game::component::TailoredMovement>(entity);

            // Create and publish the EnemySpawnEvent for this entity
            engine::event::EnemySpawnEvent event{
                static_cast<int>(entity), // Entity ID
                1,                        // Enemy type (1 for Blitzcrank)
                static_cast<int>(transform.x),
                static_cast<int>(transform.y),
                0.f, // Frequency (not used for Blitzcrank)
                0.f, // Amplitude (not used for Blitzcrank)
                0.f, // Phase (not used for Blitzcrank)
                0    // Movement type (not used for Blitzcrank)
            };
            eventBus->publish<engine::event::EnemySpawnEvent>(event);
        }

        // Iterate over all entities with T6JediTag and send their state
        for (auto entity : coordinator.GetEntitiesWithComponent<game::component::EnemyT6JediTag>())
        {
            auto& transform        = coordinator.GetComponent<game::component::Transform2D>(entity);
            auto& tailoredMovement = coordinator.GetComponent<game::component::TailoredMovement>(entity);
            // Create and publish the EnemySpawnEvent for this entity
            engine::event::EnemySpawnEvent event{
                static_cast<int>(entity), // Entity ID
                0,                        // Enemy type (0 for T6Jedi)
                static_cast<int>(transform.x),
                static_cast<int>(transform.y),
                tailoredMovement.frequency,
                tailoredMovement.amplitude,
                tailoredMovement.phase,
                tailoredMovement.movementType};
            eventBus->publish<engine::event::EnemySpawnEvent>(event);
        }

        // Iterate over all entities with EnemySpinningTag and send their state
        for (auto entity : coordinator.GetEntitiesWithComponent<game::component::EnemySpinningTag>())
        {
            auto& transform = coordinator.GetComponent<game::component::Transform2D>(entity);

            engine::event::EnemySpawnEvent event{
                static_cast<int>(entity),
                2, // Enemy type (2 for Spinning)
                static_cast<int>(transform.x),
                static_cast<int>(transform.y),
                0.f,
                0.f,
                0.f,
                0};
            eventBus->publish<engine::event::EnemySpawnEvent>(event);
        }

        // Iterate on all power-ups and send their state
        for (auto entity : coordinator.GetEntitiesWithComponent<game::component::PowerUp>())
        {
            auto& transform = coordinator.GetComponent<game::component::Transform2D>(entity);
            auto& powerUp   = coordinator.GetComponent<game::component::PowerUp>(entity);

            engine::event::PowerUpSpawnEvent event{
                static_cast<int>(powerUp.type),
                static_cast<int>(transform.x),
                static_cast<int>(transform.y)};
            eventBus->publish<engine::event::PowerUpSpawnEvent>(event);
        }
    }
} // namespace onEventTrigger
