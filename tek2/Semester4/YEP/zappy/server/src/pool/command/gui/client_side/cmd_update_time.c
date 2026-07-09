/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_update_time
*/

#include "gui_command.h"

char *get_update_time_string(server_t *server, char *buffer)
{
    snprintf(buffer, 64, "stt %ld\n", server->game->timer.frequency);
    return buffer;
}

static void run_update_time(server_t *server, client_t *client,
    char **params)
{
    char buffer[64];
    int desired_frequency = 0;

    if (!safe_atoi(params[1], &desired_frequency) || desired_frequency <= 0) {
        send_message(client, INVALID_PARAM);
        return;
    }
    server->game->timer.frequency = (size_t)desired_frequency;
    init_game_timer(server->game);
    log_server("Client %d updated game timer frequency to %d\n",
        client->fd, desired_frequency);
    send_message(client, get_update_time_string(server, buffer));
}

gui_command_t *get_update_time_command(void)
{
    static gui_command_t cmd_update_time = {
        .run = run_update_time,
        .run_all_gui = run_for_all_gui,
        .params_count = 1,
        .params_check = check_gui_command_params
    };

    return &cmd_update_time;
}
