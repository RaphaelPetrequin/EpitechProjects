/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EnemySpawnEvent
*/

#pragma once

namespace engine::event
{
    /**
     * Event structure for spawning an enemy
     */
    struct EnemySpawnEvent
    {
        int   id;            // Unique enemy ID
        int   type;          // Enemy type
        int   x;             // Initial X position
        int   y;             // Initial Y position
        float frequence;     // Movement frequency
        float amplification; // Movement amplitude
        float phase;         // Movement phase
        int   movementType;  // Type of movement pattern

        EnemySpawnEvent(int enemyId, int enemyType, int posX, int posY, float freq, float ampl, float ph, int moveType)
            : id(enemyId), type(enemyType), x(posX), y(posY), frequence(freq), amplification(ampl), phase(ph), movementType(moveType)
        { }
    };
} // namespace engine::event