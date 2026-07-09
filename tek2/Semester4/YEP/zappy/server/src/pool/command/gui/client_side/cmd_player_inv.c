/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_player_inv
*/

#include "gui_command.h"
#include "my.h"

char *get_inv_gui_format(client_t *client, char *buffer)
{
    snprintf(buffer, 256, "pin #%d %zu %zu %d %d %d %d %d %d %d\n",
        client->player->id, client->player->x, client->player->y,
        client->player->inv[0], client->player->inv[1],
        client->player->inv[2], client->player->inv[3],
        client->player->inv[4], client->player->inv[5],
        client->player->inv[6]);
    return buffer;
}

static void run_player_inv(server_t *server, client_t *client,
    char **params)
{
    int player_id = -1;
    char buffer[256];

    if (!safe_atoi(params[1], &player_id) || player_id <= 0) {
        send_message(client, INVALID_PARAM);
        return;
    }
    for (client_t *current = server->clients; current != NULL;
        current = current->next) {
        if (current->fd == player_id) {
            send_message(client, get_inv_gui_format(current, buffer));
            return;
        }
    }
    send_message(client, INVALID_PARAM);
}

gui_command_t *get_player_inventory_command(void)
{
    static gui_command_t cmd_player_inv = {
        .run = run_player_inv,
        .run_all_gui = run_for_all_gui,
        .params_count = 1,
        .params_check = check_gui_command_params
    };

    return &cmd_player_inv;
}
