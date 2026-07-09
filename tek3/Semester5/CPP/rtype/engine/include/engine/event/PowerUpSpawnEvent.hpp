/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PowerUpSpawnEvent
*/

#pragma once

namespace engine::event
{
    /**
     * Event structure for power-up spawning
     */
    struct PowerUpSpawnEvent
    {
        int powerUpType; // Type of power-up to spawn
        int x, y;   // Position of the spawned power-up

        explicit PowerUpSpawnEvent(int type, int posX, int posY)
            : powerUpType(type), x(posX), y(posY)
        { }
    };
} // namespace engine::event