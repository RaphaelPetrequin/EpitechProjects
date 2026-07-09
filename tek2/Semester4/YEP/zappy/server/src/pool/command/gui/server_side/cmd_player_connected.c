/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_player_connected
*/

#include "server_command.h"

char *get_player_connected_inv(client_t *client, char *buffer)
{
    snprintf(buffer, 256, "pin #%d %ld %ld %d %d %d %d %d %d %d\n",
        client->player->id, client->player->x, client->player->y,
        client->player->inv[FOOD], client->player->inv[LINEMATE],
        client->player->inv[DERAUMERE], client->player->inv[SIBUR],
        client->player->inv[MENDIANE], client->player->inv[PHIRAS],
        client->player->inv[THYSTAME]);
    return buffer;
}

char *get_player_connected_string(client_t *client, char *buffer)
{
    snprintf(buffer, 256, "pnw #%d %ld %ld %d %d %s\n",
        client->player->id, client->player->x, client->player->y,
        client->player->orientation, client->player->level,
        client->player->team->name);
    return buffer;
}

void send_all_connected_players(server_t *server, client_t *client)
{
    client_t *curr = server->clients;

    while (curr) {
        if (curr->authenticated && curr->player->alive &&
            curr->is_gui == false) {
            send_message(client, get_player_connected_string(curr,
                (char[256]){0}));
            send_message(client, get_player_connected_inv(curr,
                (char[256]){0}));
        }
        curr = curr->next;
    }
}
