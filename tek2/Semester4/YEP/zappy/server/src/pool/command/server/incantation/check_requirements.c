/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** check_requirements
*/

#include "server_command.h"
#include "gui_command.h"
#include "server.h"
#include <stdbool.h>

static bool check_player_count(server_t *server, client_t *client,
    int desired_count)
{
    int count = 0;

    for (client_t *c = server->clients; c; c = c->next) {
        if (c->player->x == client->player->x &&
            c->player->y == client->player->y &&
            c->player->level == client->player->level &&
            c->player->is_incanting == client->player->is_incanting) {
            count++;
        }
    }
    if (count < desired_count) {
        log_server("Client %d does not have enough players at (%ld, %ld)\n",
            client->fd, client->player->x, client->player->y);
        return false;
    }
    log_server("Client %d has enough players for incantation at (%ld, %ld)\n",
        client->fd, client->player->x, client->player->y);
    return true;
}

bool check_requirements(server_t *server, client_t *client)
{
    int p_level = client->player->level;
    const int *required_resources = resource_needs[p_level - 1];
    int x = (int)client->player->x;
    int y = (int)client->player->y;
    cell_t *cell = &server->game->map->cells[y][x];

    if (p_level < 1 || p_level > 8) {
        log_server("Client %d has invalid level %d for incantation\n",
            client->fd, p_level);
        return false;
    }
    for (int i = 1; i < RESOURCES; i++) {
        if (cell->resources[i] < required_resources[i]) {
            log_server("Client %d have not enough %d : %d vs %d\n",
                client->fd, i, required_resources[i], cell->resources[i]);
            return false;
        }
    }
    return check_player_count(server, client,
        resource_needs[p_level - 1][0]);
}
