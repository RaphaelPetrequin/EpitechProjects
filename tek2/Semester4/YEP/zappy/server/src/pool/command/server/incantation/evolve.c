/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** evolve
*/

#include "incantation.h"

static char *get_new_level_string(client_t *client, char *buffer)
{
    snprintf(buffer, 256, "Current level:%d\n",
        client->player->level);
    return buffer;
}

static void notify_level_up(server_t *server, client_t *client,
    bool has_evolved)
{
    char buffer[256];

    if (!has_evolved) {
        return;
    }
    snprintf(buffer, sizeof(buffer), "plv #%d %d\n", client->player->id,
        client->player->level);
    send_to_all_gui(server, buffer);
    send_message(client, get_new_level_string(client, (char[256]){0}));
    log_server("Client %d leveled up to level %d at tick %d\n",
        client->fd, client->player->level, server->game->timer.tick_count);
}

static void reset_client_progress(server_t *server, client_t *client,
    bool has_evolved)
{
    client_t *c = server->clients;

    for (; c; c = c->next) {
        if (c->player->x == client->player->x &&
            c->player->y == client->player->y &&
            c->player->level == client->player->level &&
            c->player->is_incanting) {
            c->player->is_incanting = false;
            c->player->i_progress = 0;
            c->player->level = has_evolved ? c->player->level + 1
            : c->player->level;
            notify_level_up(server, c, has_evolved);
        }
    }
}

static void consume_resources(server_t *server, client_t *client)
{
    int p_level = client->player->level;
    const int *required_resources = resource_needs[p_level - 1];
    int x = (int)client->player->x;
    int y = (int)client->player->y;
    cell_t *cell = &server->game->map->cells[y][x];
    char buffer[256];

    for (int i = 1; i < RESOURCES; i++) {
        cell->resources[i] -= required_resources[i];
        if (cell->resources[i] < 0) {
            cell->resources[i] = 0;
        }
    }
    snprintf(buffer, sizeof(buffer), "pie %ld %ld 1\n",
        client->player->x, client->player->y);
    send_to_all_gui(server, buffer);
    log_server("Client %d consumed resources for incantation\n", client->fd);
}

bool evolve_if_possible(server_t *server, client_t *client)
{
    char buffer[256];

    if (client->player->i_progress < INCANTATION_DELAY) {
        return false;
    }
    if (check_requirements(server, client) == false) {
        send_message(client, "ko\n");
        snprintf(buffer, sizeof(buffer), "pie %ld %ld 0\n",
            client->player->x, client->player->y);
        send_to_all_gui(server, buffer);
        reset_client_progress(server, client, false);
        log_server("Client %d failed incantation at (%ld, %ld)\n",
            client->fd, client->player->x, client->player->y);
        return true;
    }
    consume_resources(server, client);
    reset_client_progress(server, client, true);
    return true;
}
