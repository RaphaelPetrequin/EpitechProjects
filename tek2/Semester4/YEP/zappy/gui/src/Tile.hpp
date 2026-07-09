/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Tile.hpp
*/

#pragma once

#include "raylib.h"

#include <vector>

/**
 * @brief A class representing a tile in the Zappy game.
 */
class Tile
{
    public:
        Tile(int x, int y);

        void display(std::vector<Model> models) const;
        void updateResources(int q0, int q1, int q2, int q3, int q4, int q5, int q6);
        int getX() const { return x; }
        int getY() const { return y; }
        BoundingBox getBoundingBox() const { return boundingBox; }
        int getResource(int index) const { return resources[index]; }
        const int* getInventory() const { return resources; }

    private:
        int x;
        int y;
        int resources[7];
        BoundingBox boundingBox;
};

// Resource indices:
// q0 - pig         -> food
// q1 - coal        -> linemate
// q2 - iron        -> deraumere
// q3 - redstone    -> sibur
// q4 - lapis       -> mendiane
// q5 - emerald     -> phiras
// q6 - diamond     -> thystame