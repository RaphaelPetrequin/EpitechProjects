/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_time
*/

#include "gui_command.h"

char *get_time_string(server_t *server, char *buffer)
{
    snprintf(buffer, 64, "sgt %ld\n", server->game->timer.frequency);
    return buffer;
}

static void run_time(server_t *server, client_t *client,
    char **params)
{
    char buffer[64];

    (void)params;
    (void)client;
    send_message(client, get_time_string(server, buffer));
}

gui_command_t *get_time_command(void)
{
    static gui_command_t cmd_time = {
        .run = run_time,
        .run_all_gui = run_for_all_gui,
        .params_count = 0,
        .params_check = check_gui_command_params
    };

    return &cmd_time;
}
