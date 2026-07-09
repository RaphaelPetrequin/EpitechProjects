/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** System.hpp
*/

#pragma once

#include "Types.hpp"

#include <set>

namespace engine
{
    /**
     * Base class for all systems
     * Systems should inherit from this class and implement their own logic
     */
    class ISystem
    {
      public:
        std::set<Entity> mEntities;
        virtual ~ISystem() = default;
    };
} // namespace engine
