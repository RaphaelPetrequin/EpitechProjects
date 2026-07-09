/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EventBus
*/

#pragma once

#include "engine/logger/Logger.hpp"

#include <functional>
#include <mutex>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace engine::eventBus
{

    /**
     * Simple EventBus implementation for decoupled event handling
     * - subscribe<EventType>(handler): register a handler for EventType
     * - publish<EventType>(event): publish an event to all subscribers
     */
    class EventBus
    {
      public:
        /**
         * Constructor
         * @param name Optional name for the event bus (for logging/debugging)
         */
        EventBus(std::string name)
            : _name(std::move(name))
        {
            LOG_INFO_TO_FILE("EventBus '" + _name + "' created");
        }

        /**
         * Subscribe to events of type EventType
         * @tparam EventType Type of the event to subscribe to
         * @param handler Function to call when an event of EventType is published
         */
        template <typename EventType>
        void subscribe(std::function<void(const EventType&)> handler)
        {
            std::lock_guard<std::mutex> lock(_bus_mutex); // ensure thread safety while mutating subscriber list
            LOG_INFO_TO_FILE("Subscriber added to EventBus '" + _name + "' for event type '" + typeid(EventType).name() + "'");
            auto& handlers = _subscribers[typeid(EventType)];
            handlers.push_back([handler](const void* e) {
                handler(*static_cast<const EventType*>(e));
            });
        }

        /**
         * Publish an event of type EventType to all subscribers
         * @tparam EventType Type of the event to publish
         * @param event Event instance to publish
         */
        template <typename EventType>
        void publish(const EventType& event)
        {
            std::lock_guard<std::mutex> lock(_bus_mutex); // protect subscribers from concurrent modifications
            LOG_INFO_TO_FILE("EventBus '" + _name + "' publishing event of type '" + typeid(EventType).name() + "'");

            auto it = _subscribers.find(typeid(EventType));
            if (it != _subscribers.end())
            {
                // Copy the handlers list to avoid iterator invalidation if a handler subscribes again during iteration
                auto handlersCopy = it->second;
                for (auto& handler : handlersCopy)
                {
                    handler(&event);
                }
            }
        }

      private:
        std::string _name;                                                         ///< Name of the event bus for logging/debugging
        using AnyHandler = std::function<void(const void*)>;                       ///< Generic handler type
        std::unordered_map<std::type_index, std::vector<AnyHandler>> _subscribers; ///< Map of event type to list of handlers

        std::mutex _bus_mutex;
    };

} // namespace engine::eventBus
