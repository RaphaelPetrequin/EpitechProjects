/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** map
*/

#include "server.h"
#include "map.h"
#include "my.h"

static void zero_cell_resources(cell_t *cell)
{
    for (int res = 0; res < RESOURCES; res++)
        cell->resources[res] = 0;
}

static void zero_map_cells(map_t *map, size_t width, size_t height)
{
    for (size_t y = 0; y < height; y++) {
        if (!map->cells[y])
            continue;
        for (size_t x = 0; x < width; x++)
            zero_cell_resources(&map->cells[y][x]);
    }
}

void fill_map(map_t *map, size_t width, size_t height)
{
    map->width = width;
    map->height = height;
    map->cells = my_malloc(sizeof(cell_t *) * height);
    for (size_t y = 0; y < height; y++)
        map->cells[y] = my_malloc(sizeof(cell_t) * width);
    zero_map_cells(map, width, height);
}

map_t *init_empty_map(void)
{
    map_t *map = my_malloc(sizeof(map_t));

    map->width = 0;
    map->height = 0;
    map->cells = NULL;
    return map;
}
