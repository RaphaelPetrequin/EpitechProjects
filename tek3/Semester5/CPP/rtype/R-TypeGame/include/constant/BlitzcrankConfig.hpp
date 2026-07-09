/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BlitzcrankConfig
*/

#pragma once

#include <string>

namespace constant::BlitzcrankConfig
{
    const std::string BLITZCRANK_CONFIG_FILE = "assets/sprites/enemies/blitzcrank/blitzcrank.cfg"; // Path to the Blitzcrank sprite configuration file
    const int         BLITZCRANK_HEALTH      = 5;                                                  // health points
    const int         BLITZCRANK_DAMAGE      = 1;                                                  // damage per shot
    const int         BLITZCRANK_SCORE       = 150;                                                // points awarded when destroyed

} // namespace constant::BlitzcrankConfig