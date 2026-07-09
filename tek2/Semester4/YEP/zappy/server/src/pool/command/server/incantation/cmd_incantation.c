/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_incantation
*/

#include "server_command.h"
#include "gui_command.h"
#include "server.h"
#include "enum/resource.h"
#include "incantation.h"

static client_t *get_max_launched_client(server_t *server, client_t *client)
{
    client_t *max_client = NULL;
    int max_progress = 0;

    for (client_t *c = server->clients; c; c = c->next) {
        if (c->player->x == client->player->x &&
            c->player->y == client->player->y &&
            c->player->level == client->player->level &&
            c->player->is_incanting &&
            c->player->i_progress > max_progress) {
            max_progress = c->player->i_progress;
            max_client = c;
        }
    }
    return max_client;
}

static void update_all_clients(server_t *server, client_t *client,
    int i_progress)
{
    for (client_t *c = server->clients; c; c = c->next) {
        if (c->player->x == client->player->x &&
            c->player->y == client->player->y &&
            c->player->level == client->player->level &&
            c->player->is_incanting) {
            c->player->i_progress = i_progress;
        }
    }
}

/**
 * @brief Run the incantation command for a client.
 *
 * @param server
 * @param client
 * @param params
 * @return true if the waiting time is over and command was either
 * executed or failed
 * @return false if the command is still in progress
 */
static bool run_incantation(server_t *server, client_t *client,
    char **params)
{
    int fd = client->fd;
    client_t *max_client = get_max_launched_client(server, client);

    (void)params;
    if (max_client == NULL) {
        if (check_requirements(server, client) == false) {
            send_message(client, "ko\n");
            return true;
        }
        start_incantation(server, client);
        log_server("Client %d started incantation at tick %d\n",
            fd, server->game->timer.tick_count);
        return false;
    } else {
        max_client->player->i_progress++;
        update_all_clients(server, client,
            max_client->player->i_progress);
        return evolve_if_possible(server, client);
    }
    return true;
}

serv_command_t *get_incantation_command(void)
{
    static serv_command_t cmd_incantation = {
        .get_delay = get_delay_generic,
        .run = run_incantation,
        .delay = START_INCANTATION_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_incantation;
}

// command : Incantation
// do : on va dire : level up
// time : 300f
// response : k (current level)/ko
// Besoin de notifer le gui
