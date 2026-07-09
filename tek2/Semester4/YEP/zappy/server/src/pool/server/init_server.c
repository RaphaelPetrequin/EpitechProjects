/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** server.c
*/

#include "server.h"

#include <fcntl.h>

void init_server(server_t *server)
{
    if (!server)
        return;
    server->log_fd = open("logs/server/server.log",
        O_WRONLY | O_CREAT | O_TRUNC, 0644);
    server->log_fd_err = open("logs/server/server_error.log",
        O_WRONLY | O_CREAT | O_TRUNC, 0644);
    server->port = 0;
    server->clients_nb = 0;
    server->socket_fd = -1;
    server->poll_fds = NULL;
    server->nb_fds = 0;
    server->no_verbose = false;
    server->game = my_malloc(sizeof(game_t));
    server->clients = NULL;
    init_game(server->game);
}
