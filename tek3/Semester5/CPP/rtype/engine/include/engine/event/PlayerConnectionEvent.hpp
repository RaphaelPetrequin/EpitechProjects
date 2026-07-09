/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PlayerConnectionEvent
*/

#pragma once

namespace engine::event
{
    /**
     * Event structure for player connection
     */
    struct PlayerConnectionEvent
    {
        int playerId; // ID of the connected player

        explicit PlayerConnectionEvent(int id)
            : playerId(id)
        { }
    };
} // namespace engine::event