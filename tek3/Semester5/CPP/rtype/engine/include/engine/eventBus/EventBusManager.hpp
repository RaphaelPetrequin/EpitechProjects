#pragma once

#include "EventBus.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

namespace engine::eventBus
{

    using EventBusPtr = std::shared_ptr<EventBus>;

    class EventBusManager
    {
      public:
        // Get a named EventBus instance (singleton per name)
        static EventBusPtr getBus(const std::string& name)
        {
            auto it = buses.find(name);
            if (it == buses.end())
            {
                auto bus    = std::make_shared<EventBus>(name);
                buses[name] = bus;
                return bus;
            }
            return it->second;
        }

        // Register known buses (used by server to pass them to the game)
        static void addKnownBuses(const std::unordered_map<std::string, EventBusPtr>& knownBuses)
        {
            for (const auto& [name, bus] : knownBuses)
            {
                if (!bus)
                    continue;
                if (buses.find(name) != buses.end())
                {
                    std::cerr << "Warning: EventBus '" << name << "' already exists. Overwriting." << std::endl;
                }
                buses[name] = bus;
            }
        }

      private:
        static std::unordered_map<std::string, EventBusPtr> buses;
    };

    inline std::unordered_map<std::string, EventBusPtr> EventBusManager::buses;

    const std::string GLOBAL_EVENT_BUS = "global";
    const std::string SERVER_EVENT_BUS = "server";
    const std::string CLIENT_EVENT_BUS = "client";

} // namespace engine::eventBus
