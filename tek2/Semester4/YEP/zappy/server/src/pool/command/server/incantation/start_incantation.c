/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** start_incantation
*/

#include "server_command.h"
#include "gui_command.h"
#include "server.h"
#include <stdio.h>

bool client_can_evolve(client_t *client, client_t *max_client)
{
    return (max_client->player->x == client->player->x &&
            max_client->player->y == client->player->y &&
            max_client->player->level == client->player->level &&
            max_client->player->is_incanting == false);
}

void start_incantation(server_t *server, client_t *client)
{
    int players_count = 0;
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "pic %ld %ld %d",
        client->player->x, client->player->y,
        client->player->level);
    for (client_t *c = server->clients; c; c = c->next) {
        if (client_can_evolve(c, client)) {
            c->player->is_incanting = true;
            c->player->i_progress = 1;
            players_count++;
            snprintf(buffer + strlen(buffer), sizeof(buffer)
                - strlen(buffer), " #%d", c->player->id);
            send_message(c, "Elevation underway\n");
        }
    }
    snprintf(buffer + strlen(buffer), sizeof(buffer) - strlen(buffer), "\n");
    send_to_all_gui(server, buffer);
}
