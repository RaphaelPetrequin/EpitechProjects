#include "engine/eventBus/EventBusManager.hpp"

#include <iostream>
#include <memory>
#include <unordered_map>

namespace engine::eventBus
{

    static std::unordered_map<std::string, std::unique_ptr<EventBus>> buses;

    EventBusPtr EventBusManager::getBus(const std::string& name)
    {
        auto it = buses.find(name);
        if (it == buses.end())
        {
            std::cout << "[INFO] EventBus '" << name << "' created\n";
            auto      bus = std::make_unique<EventBus>(name);
            EventBus* ptr = bus.get();
            buses[name]   = std::move(bus);
            return *ptr;
        }
        return *(it->second);
    }
} // namespace engine::eventBus
