/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Audio API (client impl uses raylib, server impl is a stub)
*/

#pragma once

#include <string>
#include <map>

namespace game::audio
{
    void playShot();
    void playExplosion();
    void playButton();
    void playButtonHover();
    void playScreenReaderSound(const std::string& name);
    void playBossAlert();
} // namespace game::audio
