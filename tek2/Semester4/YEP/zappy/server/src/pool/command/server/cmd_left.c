/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_left
*/

#include "server_command.h"
#include "gui_command.h"

static void notify_gui_left(server_t *server, client_t *client)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "ppo #%d %zu %zu %d\n",
        client->player->id, client->player->x, client->player->y,
        client->player->orientation);
    send_to_all_gui(server, buffer);
}

static bool run_left(server_t *server, client_t *client, char **params)
{
    int p_or = client->player->orientation;

    (void)server;
    (void)params;
    client->player->orientation = ((p_or - 1 + 3) % 4) + 1;
    send_message(client, "ok\n");
    log_server("Client %d turned left to orientation %d\n",
        client->fd, client->player->orientation);
    notify_gui_left(server, client);
    return true;
}

serv_command_t *get_left_command(void)
{
    static serv_command_t cmd_left = {
        .get_delay = get_delay_generic,
        .run = run_left,
        .delay = LEFT_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_left;
}
