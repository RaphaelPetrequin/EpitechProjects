/*
** EPITECH PROJECT, 2025
** zapy
** File description:
** cmd_look
*/

#include "server_command.h"

static void get_tile_contents(server_t *server, client_t *client,
    size_t x, size_t y)
{
    cell_t *cell = &server->game->map->cells[y][x];

    for (int i = 0; i < RESOURCES; i++) {
        for (int j = 0; j < cell->resources[i]; j++) {
            send_message(client, resource_names[i]);
            send_message(client, " ");
        }
    }
    for (client_t *c = server->clients; c; c = c->next) {
        if (c->player->x == x && c->player->y == y)
            send_message(client, "player ");
    }
}

static void append_tile_content(server_t *server, client_t *client,
    int *first, delta_t delta)
{
    if (!(*first))
        send_message(client, ", ");
    else
        *first = 0;
    get_tile_contents(server, client, (size_t)delta.dx, (size_t)delta.dy);
}

static delta_t get_next_tile_pos(server_t *server, client_t *client,
    int depth, int i)
{
    int x = (int)client->player->x;
    int y = (int)client->player->y;
    orientation_t o = client->player->orientation;

    if (o == NORTH)
        return (delta_t){x + i - depth, y - depth};
    if (o == EAST)
        return (delta_t){x + depth, y + i - depth};
    if (o == SOUTH)
        return (delta_t){x + i - depth, y + depth};
    return (delta_t){x - depth, y + i - depth};
}

static void look_reverse(server_t *server, client_t *client)
{
    delta_t delta;
    int first = 1;
    int width = (int)server->game->map->width;
    int height = (int)server->game->map->height;

    for (int depth = 0; depth <= client->player->level; depth++) {
        for (int i = depth * 2; i >= 0; i--) {
            delta = get_next_tile_pos(server, client, depth, i);
            delta.dy = delta.dy < 0 ? height + delta.dy : delta.dy;
            delta.dx = delta.dx < 0 ? width + delta.dx : delta.dx;
            delta.dx %= width;
            delta.dy %= height;
            append_tile_content(server, client, &first, delta);
        }
    }
}

static void look_tiles(server_t *server, client_t *client)
{
    delta_t delta;
    int first = 1;
    int width = (int)server->game->map->width;
    int height = (int)server->game->map->height;

    if (client->player->orientation == SOUTH ||
        client->player->orientation == WEST) {
        look_reverse(server, client);
        return;
    }
    for (int depth = 0; depth <= client->player->level; depth++) {
        for (int i = 0; i <= depth * 2; i++) {
            delta = get_next_tile_pos(server, client, depth, i);
            delta.dy = delta.dy < 0 ? height + delta.dy : delta.dy;
            delta.dx = delta.dx < 0 ? width + delta.dx : delta.dx;
            delta.dx %= width;
            delta.dy %= height;
            append_tile_content(server, client, &first, delta);
        }
    }
}

static bool run_look(server_t *server, client_t *client, char **params)
{
    (void)params;
    send_message(client, "[");
    look_tiles(server, client);
    send_message(client, "]\n");
    log_server("Player %d executed look command\n", client->player->id);
    return true;
}

serv_command_t *get_look_command(void)
{
    static serv_command_t cmd_look = {
        .get_delay = get_delay_generic,
        .run = run_look,
        .delay = LOOK_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_look;
}

// No need to notify GUI for look command
