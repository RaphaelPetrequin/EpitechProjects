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
     * Event structure for updating the score
     */
    struct ScoreUpdateEvent
    {
        int   score;          // Updated score value

        ScoreUpdateEvent(int newScore)
            : score(newScore)
        { }
    };
} // namespace engine::event