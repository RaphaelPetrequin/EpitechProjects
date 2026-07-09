/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** free_map
*/

#include "server.h"
#include "map.h"
#include "my.h"

void free_map(void *map_ptr)
{
    map_t *map = (map_t *)map_ptr;

    if (map == NULL)
        return;
    if (!map->cells) {
        my_free(map);
        return;
    }
    for (size_t y = 0; y < map->height; y++)
        my_free(map->cells[y]);
    my_free(map->cells);
    my_free(map);
    map_ptr = NULL;
}
