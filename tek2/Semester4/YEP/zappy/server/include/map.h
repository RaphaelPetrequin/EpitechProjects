/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** map
*/

#ifndef MAP_H
    #define MAP_H

    #include <stddef.h>
    #include <stdlib.h>

    #include "enum/resource.h"
    #include "my.h"

typedef struct server_s server_t;

typedef struct cell_s {
    int resources[RESOURCES];
} cell_t;

typedef struct map_s {
    size_t width;
    size_t height;
    cell_t **cells;
} map_t;

map_t *init_empty_map(void);
void fill_map(map_t *map, size_t width, size_t height);
void random_spawn(map_t *map);
void random_eggs_spawn(server_t *server);
void regenerate_resources(server_t *server);
void free_map(void *map);
char *get_tile_string(server_t *server, int x, int y);

#endif // MAP_H
