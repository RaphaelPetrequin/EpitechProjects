/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Components
*/

#pragma once

#include <cstddef>

namespace snake::component
{
    struct GridPosition
    {
        int x{0};
        int y{0};
    };

    enum class Direction
    {
        Up,
        Down,
        Left,
        Right
    };

    struct SnakeMetadata
    {
        std::size_t order{0};
        bool        isHead{false};
        Direction   currentDirection{Direction::Right};
        Direction   pendingDirection{Direction::Right};
    };

    struct ObstacleTag
    {
    };

    struct Velocity
    {
        float x{0.0f};
        float y{0.0f};
    };

    struct FoodTag
    {
    };
} // namespace snake::component
