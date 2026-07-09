/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_eject
*/

#include "server_command.h"
#include "gui_command.h"
#include "enum/orientation.h"
#include "player.h"
#include "client.h"
#include "server.h"
#include "my.h"

#include <stdio.h>
#include <string.h>

static int get_opposite_direction(orientation_t orientation)
{
    switch (orientation) {
        case NORTH:
            return 5;
        case EAST:
            return 7;
        case SOUTH:
            return 1;
        case WEST:
            return 3;
        default:
            return 0;
    }
}

static void eject_client(client_t *client, orientation_t direction,
    size_t map_width, size_t map_height)
{
    switch (direction) {
        case NORTH:
            client->player->y = (client->player->y == 0) ?
                map_height - 1 : client->player->y - 1;
            break;
        case SOUTH:
            client->player->y = (client->player->y + 1) % map_height;
            break;
        case EAST:
            client->player->x = (client->player->x + 1) % map_width;
            break;
        case WEST:
            client->player->x = (client->player->x == 0) ?
                map_width - 1 : client->player->x - 1;
            break;
        default:
            break;
    }
}

static void send_egg_destruction(server_t *server, egg_t *egg)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "edi %d\n", egg->id);
    send_to_all_gui(server, buffer);
}

static void destroy_egg_on_tile(server_t *server, size_t x, size_t y)
{
    egg_t **egg = &server->game->eggs;
    egg_t *tmp = NULL;

    while (*egg) {
        if ((*egg)->x == x && (*egg)->y == y) {
            tmp = *egg;
            *egg = (*egg)->next;
            send_egg_destruction(server, tmp);
            log_server("Egg %d destroyed at (%zu, %zu)\n",
                tmp->id, x, y);
            my_free(tmp);
        } else {
            egg = &(*egg)->next;
        }
    }
}

static void notify_ejection(server_t *server, client_t *curr, int dir)
{
    char buffergui[512];
    char buffermessage[256];

    snprintf(buffermessage, sizeof(buffermessage), "eject %d\n", dir);
    snprintf(buffergui, sizeof(buffergui), "ppo #%d %zu %zu %d\n",
        curr->player->id, curr->player->x, curr->player->y,
        curr->player->orientation);
    send_message(curr, buffermessage);
    log_server("Client %d was ejected from tile (%zu, %zu)"
        "in direction %d\n",
        curr->fd, curr->player->x, curr->player->y, dir);
    send_to_all_gui(server, buffergui);
}

static int eject_clients_on_tile(server_t *server, client_t *client)
{
    int ejected = 0;
    size_t width = server->game->map->width;
    size_t height = server->game->map->height;
    client_t *curr = server->clients;
    int dir = get_opposite_direction(client->player->orientation);

    while (curr) {
        if (curr != client &&
            curr->player->x == client->player->x &&
            curr->player->y == client->player->y && curr->is_gui == false
            && curr->authenticated) {
            eject_client(curr, client->player->orientation, width, height);
            notify_ejection(server, curr, dir);
            ejected = 1;
        }
        curr = curr->next;
    }
    return ejected;
}

static bool run_eject(server_t *server, client_t *client, char **params)
{
    int ejected = eject_clients_on_tile(server, client);

    (void)params;
    destroy_egg_on_tile(server, client->player->x, client->player->y);
    send_message(client, ejected ? "ok\n" : "ko\n");
    log_server("Client %d eject clients on tile (%zu, %zu)\n",
        client->fd, client->player->x, client->player->y);
    return true;
}

serv_command_t *get_eject_command(void)
{
    static serv_command_t cmd_eject = {
        .get_delay = get_delay_generic,
        .run = run_eject,
        .delay = EJECT_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_eject;
}
