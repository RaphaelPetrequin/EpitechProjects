/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** resource.h
*/

#ifndef RESOURCE_H
    #define RESOURCE_H

    #define RESOURCES 7

typedef enum resource_type_e {
    FOOD,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME,
    UNDEFINED
} resource_type_t;

extern const double resource_densities[RESOURCES];
extern const char *resource_names[RESOURCES];

extern const int resource_needs[7][RESOURCES];

#endif
