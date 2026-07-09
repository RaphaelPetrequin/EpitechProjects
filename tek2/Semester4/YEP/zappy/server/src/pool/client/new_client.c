/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** client
*/

#include "server.h"
#include "client.h"
#include "my.h"

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static void update_server_poll(server_t *server, int client_fd)
{
    server->poll_fds[server->nb_fds].fd = client_fd;
    server->poll_fds[server->nb_fds].events = POLLIN;
    server->nb_fds++;
}

static int accept_fd(server_t *server, struct sockaddr_in *addr,
    socklen_t *addrlen)
{
    int client_fd = accept(server->socket_fd,
        (struct sockaddr *)addr, addrlen);

    if (client_fd < 0)
        perror("accept");
    return client_fd;
}

static bool can_accept_more_clients(server_t *server, int client_fd)
{
    if (server->nb_fds >= MAX_CLIENTS) {
        close(client_fd);
        return false;
    }
    return true;
}

static client_t *create_client(int client_fd, server_t *server)
{
    client_t *client = calloc(1, sizeof(client_t));

    if (!client) {
        close(client_fd);
        return NULL;
    }
    client->fd = client_fd;
    client->log_fd = -1;
    client->next = server->clients;
    client->is_gui = false;
    client->authenticated = false;
    client->awaiting_count = 0;
    client->player = malloc(sizeof(player_t));
    init_player(client->player, server->game->next_player_id, 0, 0);
    server->game->next_player_id++;
    server->game->players = add_player(server->game->players, client->player);
    for (size_t i = 0; i <= MAX_COMMANDS; i++) {
        client->cmd[i] = NULL;
    }
    return client;
}

void accept_new_client(server_t *server)
{
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);
    int client_fd = accept_fd(server, &addr, &addrlen);
    client_t *client = create_client(client_fd, server);

    if (client_fd < 0 || !can_accept_more_clients(server, client_fd)) {
        if (client_fd >= 0)
            close(client_fd);
        my_free(client->player);
        my_free(client);
        return;
    }
    update_server_poll(server, client_fd);
    if (!client)
        return;
    server->clients = client;
    send_message(client, "WELCOME\n");
    log_server("New client connected: %d from %s:%d\n",
        client_fd, inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
}
