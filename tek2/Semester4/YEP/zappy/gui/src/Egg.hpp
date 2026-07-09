/*
** EPITECH PROJECT, 2024
** Zaapy
** File description:
** Egg.hpp
*/

#include "raylib.h"

#pragma once

class Egg
{
    public:
        Egg(int id, int playerId, int x, int y)
            : id(id), playerId(playerId), x(x), y(y) {}

        int getId() const { return id; }
        int getPlayerId() const { return playerId; }
        int getX() const { return x; }
        int getY() const { return y; }

        void display(Model flower) const;

    private:
        int id = -1;
        int playerId = -1;
        int x = -1;
        int y = -1;
};