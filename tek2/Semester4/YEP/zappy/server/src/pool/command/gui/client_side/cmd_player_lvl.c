/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_player_lvl
*/

#include "gui_command.h"
#include "my.h"

char *get_player_level_string(client_t *client, char *buffer)
{
    snprintf(buffer, 256, "plv #%d %d\n", client->player->id,
        client->player->level);
    return buffer;
}

static void run_player_lvl(server_t *server, client_t *client,
    char **params)
{
    int player_id = -1;
    int fd = client->fd;
    char buffer[256];

    if (!safe_atoi(params[1], &player_id) || player_id <= 0) {
        send_message(client, INVALID_PARAM);
        return;
    }
    (void)client;
    for (client_t *current = server->clients; current != NULL;
        current = current->next) {
        if (current->fd == player_id) {
            send_message(client, get_player_level_string(current, buffer));
            log_server("Client %d requested level of player %d: %d\n",
                fd, player_id, current->player->level);
            return;
        }
    }
    send_message(client, INVALID_PARAM);
}

gui_command_t *get_player_level_command(void)
{
    static gui_command_t cmd_player_lvl = {
        .run = run_player_lvl,
        .run_all_gui = run_for_all_gui,
        .params_count = 1,
        .params_check = check_gui_command_params
    };

    return &cmd_player_lvl;
}
