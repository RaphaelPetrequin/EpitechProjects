/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Types.hpp
*/

#pragma once

#include <bitset>
#include <cstdint>

namespace engine
{
    using Entity        = std::uint32_t; // Entity identifier type
    using ComponentType = std::uint8_t;  // Component type identifier type

    inline constexpr Entity        MAX_ENTITIES   = 10000; // Maximum number of entities in the system
    inline constexpr ComponentType MAX_COMPONENTS = 32;    // Maximum number of different component types

    using Signature = std::bitset<MAX_COMPONENTS>; // Signature to represent component composition of an entity
} // namespace engine
