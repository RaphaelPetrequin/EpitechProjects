/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** command
*/

#include "enum/resource.h"

const double resource_densities[RESOURCES] = {
    0.50, // FOOD
    0.30, // LINEMATE
    0.15, // DERAUMERE
    0.10, // SIBUR
    0.10, // MENDIANE
    0.08, // PHIRAS
    0.05  // THYSTAME
};

const char *resource_names[RESOURCES] = {
    "food",
    "linemate",
    "deraumere",
    "sibur",
    "mendiane",
    "phiras",
    "thystame"
};

// The first index is the nb of players needed to level up,
const int resource_needs[7][RESOURCES] = {
    {1, 1, 0, 0, 0, 0, 0}, // Level 1->2
    {2, 1, 1, 1, 0, 0, 0}, // Level 2->3
    {2, 2, 0, 1, 0, 2, 0}, // Level 3->4
    {4, 1, 1, 2, 0, 1, 0}, // Level 4->5
    {4, 1, 2, 1, 3, 0, 0}, // Level 5->6
    {6, 1, 2, 3, 0, 1, 0}, // Level 6->7
    {6, 2, 2, 2, 2, 2, 1}  // Level max
};
