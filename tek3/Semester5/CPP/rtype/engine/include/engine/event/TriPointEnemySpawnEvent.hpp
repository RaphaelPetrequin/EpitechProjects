/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** TriPointEnemySpawnEvent
*/

#pragma once

namespace engine::event
{
    /**
     * Event structure for spawning a tri-point moving enemy
     */
    struct TriPointEnemySpawnEvent
    {
        int id;      // Unique enemy ID
        int type;    // Enemy type
        int originX; // Initial X position
        int originY; // Initial Y position
        int point1X; // X coordinate of first control point
        int point1Y; // Y coordinate of first control point
        int point2X; // X coordinate of second control point
        int point2Y; // Y coordinate of second control point

        TriPointEnemySpawnEvent(int enemyId, int enemyType, int originX, int originY,
                                int p1X, int p1Y, int p2X, int p2Y)
            : id(enemyId), type(enemyType), originX(originX), originY(originY), point1X(p1X), point1Y(p1Y), point2X(p2X), point2Y(p2Y)
        { }
    };
} // namespace engine::event