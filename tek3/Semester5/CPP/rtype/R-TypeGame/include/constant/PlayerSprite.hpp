/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PlayerSprite
*/

#pragma once

#include <array>
#include <string_view>

namespace constant::playerSprite
{
    constexpr std::array<std::string_view, 4> PLAYERS_SPRITES = {
        "assets/sprites/players/blue/blue.cfg",
        "assets/sprites/players/green/green.cfg",
        "assets/sprites/players/pink/pink.cfg",
        "assets/sprites/players/purple/purple.cfg"};
} // namespace constant::playerSprite