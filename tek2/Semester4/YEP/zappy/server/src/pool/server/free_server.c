/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** free_server
*/

#include "my.h"
#include "server.h"
#include "team.h"
#include "player.h"

static void free_all_clients(client_t *clients)
{
    client_t *current = clients;
    client_t *next;

    while (current != NULL) {
        next = current->next;
        for (size_t i = 0; i <= MAX_COMMANDS; i++) {
            my_free(current->cmd[i]);
        }
        if (current->log_fd >= 0) {
            close(current->log_fd);
        }
        if (current->fd >= 0) {
            close(current->fd);
        }
        my_free(current);
        current = next;
    }
}

void free_server(server_t *server)
{
    if (server == NULL)
        return;
    if (server->log_fd >= 0)
        close(server->log_fd);
    if (server->log_fd_err >= 0)
        close(server->log_fd_err);
    if (server->socket_fd >= 0)
        close(server->socket_fd);
    my_free(server->poll_fds);
    free_game(server->game);
    free_all_clients(server->clients);
    my_free(server);
    server = NULL;
}
