/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputState.hpp
*/

#pragma once

namespace game::core
{

    /**
     * Input state structure representing the current state of user inputs
     * left, right, up, down movement directions
     * shoot action button
     */
    struct InputState
    {
        bool left{false};
        bool right{false};
        bool up{false};
        bool down{false};
        bool shoot{false};
    };

} // namespace game::core