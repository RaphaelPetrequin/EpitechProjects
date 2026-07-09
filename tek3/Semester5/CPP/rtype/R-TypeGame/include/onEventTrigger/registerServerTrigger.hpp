/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** registerTrigger
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "engine/event/EnemySpawnEvent.hpp"
#include "engine/event/PlayerConnectionEvent.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "game/component/IComponents.hpp"
#include "onEventTrigger/onPlayerConnected.hpp"

namespace onEventTrigger
{
    /**
     * Register event triggers to the server event bus
     * Triggers are functions that respond to specific events on the bus
     * @param coordinator Reference to the engine coordinator
     */
    static void registerServerTrigger(engine::Coordinator& coordinator)
    {
        engine::eventBus::EventBusPtr serverEventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS);

        // Trigger to send game state to newly connected player
        serverEventBus->subscribe<engine::event::PlayerConnectionEvent>(
            [&coordinator](const engine::event::PlayerConnectionEvent& event) {
                onEventTrigger::onPlayerConnected(event.playerId, coordinator);
            });
    }
} // namespace onEventTrigger