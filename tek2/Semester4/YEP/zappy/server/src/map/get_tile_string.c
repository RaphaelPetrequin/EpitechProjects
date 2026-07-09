/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** print_tile
*/

#include "server.h"
#include "map.h"
#include "enum/resource.h"

char *get_tile_string(server_t *server, int x, int y)
{
    char tile_buffer[512];
    char *result = NULL;

    if (x < 0 || (size_t)x >= server->game->map->width ||
        y < 0 || (size_t)y >= server->game->map->height) {
        return NULL;
    }
    snprintf(tile_buffer, 512,
        "bct %d %d %d %d %d %d %d %d %d\n",
        x, y,
        server->game->map->cells[y][x].resources[FOOD],
        server->game->map->cells[y][x].resources[LINEMATE],
        server->game->map->cells[y][x].resources[DERAUMERE],
        server->game->map->cells[y][x].resources[SIBUR],
        server->game->map->cells[y][x].resources[MENDIANE],
        server->game->map->cells[y][x].resources[PHIRAS],
        server->game->map->cells[y][x].resources[THYSTAME]);
    result = strdup(tile_buffer);
    return result;
}
