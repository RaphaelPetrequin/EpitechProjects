/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** server_command
*/

#include "server_command.h"
#include "my.h"

int get_delay_generic(serv_command_t *self)
{
    return self->delay;
}

bool check_param_amount(serv_command_t *cmd, client_t *client,
    char **command_content)
{
    if (client->player->alive == 0) {
        return false;
    }
    for (size_t i = 1; i < (size_t)cmd->params_count + 1; i++) {
        if (command_content[i] == NULL) {
            return false;
        }
    }
    if (command_content[cmd->params_count + 1] != NULL) {
        return false;
    }
    return true;
}
