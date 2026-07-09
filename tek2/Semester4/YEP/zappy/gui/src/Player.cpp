/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Player.cpp
*/

#include "Player.hpp"

#define CENTER_OFFSET 0.5f

/**
 * @brief Displays the player model at the specified position and orientation.
 *
 * @param steve The model of the player to be displayed.
 */
void Player::display(Model steve) const
{
    float tileSize = 0.4f;
    float tileSpan = 5 * tileSize;
    float centerX = (x * tileSpan + (5 * tileSize) / 2.0f) - CENTER_OFFSET;
    float centerZ = (y * tileSpan + (5 * tileSize) / 2.0f) - CENTER_OFFSET;
    Vector3 position = { centerX, 0.70f, centerZ };

    // Orientation: 1 = North, 2 = East, 3 = South, 4 = West
    float rotationY = 0.0f;
    switch (orientation) {
        case 1: rotationY = 180.0f;   break; // North
        case 2: rotationY = 90.0f; break; // East
        case 3: rotationY = 0.0f; break; // South
        case 4: rotationY = 270.0f;  break; // West
        default: break;
    }

    DrawModelEx(
        steve,
        position,
        (Vector3){0, 1, 0}, // Rotate around Y axis
        rotationY,
        (Vector3){0.022f, 0.022f, 0.022f},
        WHITE
    );
}