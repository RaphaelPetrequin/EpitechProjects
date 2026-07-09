/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** remove_used_command
*/

#include "client.h"
#include "my.h"

void remove_used_command(client_t *client)
{
    if (client == NULL || client->cmd[0] == NULL)
        return;
    my_free(client->cmd[0]);
    for (size_t i = 1; i < MAX_COMMANDS; i++) {
        client->cmd[i - 1] = client->cmd[i];
    }
    client->cmd[MAX_COMMANDS - 1] = NULL;
}
