/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_fork
*/

#include "server_command.h"
#include "gui_command.h"

static void notify_gui_fork(server_t *server, client_t *client)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "pfk #%d\n", client->player->id);
    send_to_all_gui(server, buffer);
}

static void lay_egg(server_t *server, client_t *client, int egg_id)
{
    egg_t *new_egg = my_malloc(sizeof(egg_t));

    new_egg->id = egg_id;
    new_egg->x = client->player->x;
    new_egg->y = client->player->y;
    new_egg->team = client->player->team;
    new_egg->next = server->game->eggs;
    server->game->eggs = new_egg;
}

static bool run_fork(server_t *server, client_t *client, char **params)
{
    (void)params;
    (void)server;
    client->player->team->slots++;
    lay_egg(server, client, server->game->next_egg_id);
    server->game->next_egg_id++;
    send_message(client, "ok\n");
    notify_gui_fork(server, client);
    log_server("Client %d forked a new player\n", client->fd);
    return true;
}

serv_command_t *get_fork_command(void)
{
    static serv_command_t cmd_fork = {
        .get_delay = get_delay_generic,
        .run = run_fork,
        .delay = FORK_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_fork;
}
