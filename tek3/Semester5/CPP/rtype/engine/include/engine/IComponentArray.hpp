/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IComponentArray.hpp
*/

#pragma once

#include "Types.hpp"

namespace engine
{
    /**
     * Interface for a component array
     * Used internally by the Coordinator to manage component storage
     */
    class IComponentArray
    {
      public:
        virtual ~IComponentArray()           = default;
        virtual void EntityDestroyed(Entity) = 0;
    };
} // namespace engine
