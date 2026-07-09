/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_right
*/

#include "server_command.h"
#include "gui_command.h"

static void notify_gui_right(server_t *server, client_t *client)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "ppo #%d %zu %zu %d\n",
        client->player->id, client->player->x, client->player->y,
        client->player->orientation);
    send_to_all_gui(server, buffer);
}

static bool run_right(server_t *server, client_t *client,
    char **params)
{
    (void)server;
    (void)params;
    client->player->orientation = (client->player->orientation) % 4 + 1;
    send_message(client, "ok\n");
    notify_gui_right(server, client);
    log_server("Player %d turned right to orientation %d\n",
        client->player->id, client->player->orientation);
    return true;
}

serv_command_t *get_right_command(void)
{
    static serv_command_t cmd_right = {
        .get_delay = get_delay_generic,
        .run = run_right,
        .delay = RIGHT_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_right;
}
