/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** send_to_all_gui
*/

#include "server.h"
#include "client.h"
#include "gui_command.h"

void send_to_all_gui(server_t *server, const char *message)
{
    client_t *current = server->clients;

    while (current) {
        if (current->is_gui && current->authenticated) {
            send_message(current, message);
        }
        current = current->next;
    }
}
