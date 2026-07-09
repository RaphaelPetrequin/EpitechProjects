/*
** EPITECH PROJECT, 2024
** Zaapy
** File description:
** Egg.cpp
*/

#include "Egg.hpp"

#define CENTER_OFFSET 0.5f

/**
 * @brief Displays the egg model at the specified position.
 *
 * @param flower The model of the egg (flower) to be displayed.
 */
void Egg::display(Model flower) const
{
    float tileSize = 0.4f;
    float tileSpan = 5 * tileSize;
    float centerX = (x * tileSpan + (5 * tileSize) / 2.0f) - CENTER_OFFSET;
    float centerZ = (y * tileSpan + (5 * tileSize) / 2.0f) - CENTER_OFFSET;
    Vector3 position = { centerX, 0.5f, centerZ };

    DrawModelEx(
        flower,
        position,
        (Vector3){0, 1, 0},
        0.0f,
        (Vector3){0.16f, 0.16f, 0.16f},
        WHITE
    );
}

