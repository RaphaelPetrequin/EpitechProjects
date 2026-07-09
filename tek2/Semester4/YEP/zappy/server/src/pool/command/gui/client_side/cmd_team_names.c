/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_team_names
*/

#include "gui_command.h"

static void run_team_name(server_t *server, client_t *client,
    char **params)
{
    int fd = client->fd;

    (void)params;
    (void)client;
    for (size_t i = 0; server->game->teams[i]; i++) {
        dprintf(fd, "tna %s\n", server->game->teams[i]->name);
    }
}

gui_command_t *get_all_teams_command(void)
{
    static gui_command_t cmd_team_name = {
        .run = run_team_name,
        .run_all_gui = run_for_all_gui,
        .params_count = 0,
        .params_check = check_gui_command_params
    };

    return &cmd_team_name;
}
