/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** egg_layed_content
*/

#include "gui_command.h"
#include "my.h"

/**
 * @brief
 * An egg was laid by a player, and this function is used to notify
 * all GUI clients about the new egg.
 * @param server The server instance containing the eggs.
 * @param client The client to which the egg information will be sent.
 * @param egg_id The ID of the egg to be sent.
 */
void send_egg_layed(server_t *server, client_t *client, int egg_id)
{
    int fd = client->fd;
    egg_t *egg = server->game->eggs;
    char buffer[256];

    while (egg) {
        if (egg->id == egg_id) {
            snprintf(buffer, sizeof(buffer), "enw #%d #%d %ld %ld\n",
                egg->id, fd, egg->x, egg->y);
            send_to_all_gui(server, buffer);
            return;
        }
        egg = egg->next;
    }
    send_message(client, INVALID_PARAM);
}

/**
 * @brief
 * Sends all eggs that have been laid to the client.
 * Muss be called on every Guig connection
 * This function iterates through all eggs in the server and sends their
 * information to the client.
 * @param server The server instance containing the eggs.
 * @param client The client to which the egg information will be sent.
 */
void send_all_eggs_layed(server_t *server, client_t *client)
{
    int fd = client->fd;
    egg_t *egg = server->game->eggs;
    char buffer[256];

    if (server->game->display_eggs == false) {
        send_message(client, "deg 0\n");
    } else {
        send_message(client, "deg 1\n");
    }
    while (egg) {
        snprintf(buffer, sizeof(buffer), "enw %d %d %ld %ld\n",
            egg->id, fd, egg->x, egg->y);
        send_message(client, buffer);
        buffer[0] = '\0';
        egg = egg->next;
    }
}
