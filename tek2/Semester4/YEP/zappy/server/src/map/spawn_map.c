/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** spawn_map
*/

#include "server.h"
#include "map.h"
#include "gui_command.h"
#include "enum/resource.h"

static void fill_deficit_resources(map_t *map, int res,
    int nb_ressource, int res_id)
{
    int cells = (int)(map->width * map->height);
    int desired_quantity = (int)(cells * resource_densities[res]);
    int deficit = 0;
    size_t x;
    size_t y;

    if (desired_quantity < 1)
        desired_quantity = 1;
    if (nb_ressource < desired_quantity) {
        deficit = desired_quantity - nb_ressource;
        for (int i = 0; i < deficit; i++) {
            x = (size_t)rand() % map->width;
            y = (size_t)rand() % map->height;
            map->cells[y][x].resources[res_id]++;
        }
    }
}

void regenerate_resources(server_t *server)
{
    map_t *map = server->game->map;
    int resources[RESOURCES] = {0};
    gui_command_t *cmd = get_map_content_command();

    for (size_t y = 0; y < map->height; y++) {
        for (size_t x = 0; x < map->width; x++) {
            resources[0] += map->cells[y][x].resources[0];
            resources[1] += map->cells[y][x].resources[1];
            resources[2] += map->cells[y][x].resources[2];
            resources[3] += map->cells[y][x].resources[3];
            resources[4] += map->cells[y][x].resources[4];
            resources[5] += map->cells[y][x].resources[5];
            resources[6] += map->cells[y][x].resources[6];
        }
    }
    for (int res = 0; res < RESOURCES; res++) {
        fill_deficit_resources(map, res, resources[res], res);
    }
    cmd->run_all_gui(cmd, server, NULL);
}

void random_spawn(map_t *map)
{
    int cells = (int)(map->width * map->height);
    int quantity;
    size_t x;
    size_t y;

    srand((unsigned int)time(NULL));
    for (int res = 0; res < RESOURCES; res++) {
        quantity = (int)(cells * resource_densities[res]);
        if (quantity < 1)
            quantity = 1;
        for (int i = 0; i < quantity; i++) {
            x = (size_t)rand() % map->width;
            y = (size_t)rand() % map->height;
            map->cells[y][x].resources[res]++;
        }
    }
}
