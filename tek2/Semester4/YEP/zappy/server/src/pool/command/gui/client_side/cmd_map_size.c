/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** get_map_size_command
*/

#include "gui_command.h"

static void run_map_size(server_t *server, client_t *client,
    char **params)
{
    char buffer[64];

    (void)params;
    snprintf(buffer, sizeof(buffer), "msz %ld %ld\n",
        server->game->map->width, server->game->map->height);
    send_message(client, buffer);
    log_server("Client %d requested map size: %ld x %ld\n",
        client->fd, server->game->map->width, server->game->map->height);
}

gui_command_t *get_map_size_command(void)
{
    static gui_command_t cmd_map_size = {
        .run = run_map_size,
        .run_all_gui = run_for_all_gui,
        .params_count = 0,
        .params_check = check_gui_command_params
    };

    return &cmd_map_size;
}
