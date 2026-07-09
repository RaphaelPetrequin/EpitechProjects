/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_broadcast
*/

#include "server.h"
#include "server_command.h"
#include "gui_command.h"

#include <math.h>
#include <string.h>

static delta_t get_wrapped_delta(client_t *emitter, client_t *receiver,
    int width, int height)
{
    delta_t delta;

    delta.dx = (int)(receiver->player->x - emitter->player->x);
    delta.dy = (int)(receiver->player->y - emitter->player->y);
    if (abs(delta.dx) > width / 2)
        delta.dx += (delta.dx > 0) ? -width : width;
    if (abs(delta.dy) > height / 2)
        delta.dy += (delta.dy > 0) ? -height : height;
    return delta;
}

static size_t direction_north(int dx, int dy)
{
    if (dy < 0) {
        if (dx == 0)
            return 1;
        if (dx < 0)
            return 8;
        return 2;
    }
    if (dy > 0) {
        if (dx == 0)
            return 5;
        if (dx < 0)
            return 6;
        return 4;
    }
    if (dx < 0)
        return 7;
    return 3;
}

static size_t direction_east(int dx, int dy)
{
    if (dx > 0) {
        if (dy == 0)
            return 1;
        if (dy < 0)
            return 8;
        return 2;
    }
    if (dx < 0) {
        if (dy == 0)
            return 5;
        if (dy < 0)
            return 6;
        return 4;
    }
    if (dy < 0)
        return 7;
    return 3;
}

static size_t direction_south(int dx, int dy)
{
    if (dy > 0) {
        if (dx == 0)
            return 1;
        if (dx > 0)
            return 8;
        return 2;
    }
    if (dy < 0) {
        if (dx == 0)
            return 5;
        if (dx > 0)
            return 6;
        return 4;
    }
    if (dx > 0)
        return 7;
    return 3;
}

static size_t direction_west(int dx, int dy)
{
    if (dx < 0) {
        if (dy == 0)
            return 1;
        if (dy > 0)
            return 8;
        return 2;
    }
    if (dx > 0) {
        if (dy == 0)
            return 5;
        if (dy > 0)
            return 6;
        return 4;
    }
    if (dy > 0)
        return 7;
    return 3;
}

// Calculate broadcast direction based on orientation
static size_t calculate_sound_direction(client_t *emitter, client_t *receiver,
    int width, int height)
{
    delta_t delta = get_wrapped_delta(emitter, receiver, width, height);

    if (delta.dx == 0 && delta.dy == 0)
        return 0;
    switch (receiver->player->orientation) {
        case NORTH:
            return direction_north(delta.dx, delta.dy);
        case EAST:
            return direction_east(delta.dx, delta.dy);
        case SOUTH:
            return direction_south(delta.dx, delta.dy);
        case WEST:
            return direction_west(delta.dx, delta.dy);
        default:
            return 0;
    }
}

static void send_broadcast_response(client_t *receiver, size_t direction,
    const char *message)
{
    char response[1024];

    snprintf(response, sizeof(response), "message %ld, %s\n", direction,
        message);
    send_message(receiver, response);
}

static void notify_gui_broadcast(server_t *server, const char *message, int id)
{
    char response[1024];

    snprintf(response, sizeof(response), "pbc #%d %s\n", id, message);
    send_to_all_gui(server, response);
}

bool run_broadcast(server_t *server, client_t *client, char **params)
{
    const char *message = params[1];
    client_t *current = server->clients;
    size_t direction = 0;

    while (current) {
        if (current->fd != client->fd && !current->is_gui &&
            current->authenticated && current->player->alive) {
            direction = calculate_sound_direction(
                client, current, (int)server->game->map->width,
                (int)server->game->map->height
            );
            send_broadcast_response(current, direction, message);
        }
        current = current->next;
    }
    send_message(client, "ok\n");
    notify_gui_broadcast(server, message, client->player->id);
    log_server("Player %d broadcasted message: %s\n", client->player->id,
        message);
    return true;
}

serv_command_t *get_broadcast_command(void)
{
    static serv_command_t cmd_broadcast = {
        .get_delay = get_delay_generic,
        .run = run_broadcast,
        .delay = BROADCAST_DELAY,
        .params_count = 1,
        .params_check = check_param_amount
    };

    return &cmd_broadcast;
}
