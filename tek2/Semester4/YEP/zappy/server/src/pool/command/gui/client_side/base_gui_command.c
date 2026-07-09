/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** base_gui_command
*/

#include "gui_command.h"

static bool check_gui_param_amount(gui_command_t *cmd,
    char **command_content)
{
    for (size_t i = 1; i < (size_t)cmd->params_count + 1; i++) {
        if (command_content[i] == NULL) {
            log_server_err("Client sent too few parameters for command '%s'\n",
                command_content[0]);
            return false;
        }
    }
    if (command_content[cmd->params_count + 1] != NULL) {
        log_server_err("Client sent too many parameters for command '%s'\n",
            command_content[0]);
        return false;
    }
    return true;
}

bool check_gui_command_params(gui_command_t *self, client_t *client,
    char **command_content)
{
    if (check_gui_param_amount(self, command_content)) {
        return true;
    } else {
        send_message(client, INVALID_PARAM);
        return false;
    }
}

void run_for_all_gui(gui_command_t *self, server_t *server,
    char **params)
{
    client_t *current = server->clients;

    while (current) {
        if (current->is_gui && current->authenticated) {
            self->run(server, current, params);
        }
        current = current->next;
    }
}
