/*
** EPITECH PROJECT, 2025
** Scripts
** File description:
** loop
*/

#include "server.h"
#include "client.h"

#include <sys/time.h>

static int init_pollfds(server_t *server)
{
    server->poll_fds = calloc(MAX_CLIENTS + 1, sizeof(struct pollfd));
    if (!server->poll_fds) {
        perror("calloc");
        return 84;
    }
    server->nb_fds = 1;
    server->poll_fds[0].fd = server->socket_fd;
    server->poll_fds[0].events = POLLIN;
    return 0;
}

static void handle_new_connections(server_t *server)
{
    if (server->poll_fds[0].revents & POLLIN) {
        accept_new_client(server);
    }
}

static void handle_clients_io(server_t *server)
{
    for (size_t i = 1; i < server->nb_fds; ++i) {
        if (server->poll_fds[i].revents & POLLIN) {
            handle_client_input(server, (int)i);
        }
    }
}

static void handle_tick(server_t *server)
{
    s_timer_t timer;

    update_game_timer(server->game);
    timer = server->game->timer;
    if ((timer.current_tick - timer.last_tick) >= timer.tick_interval) {
        update_game(server);
        server->game->timer.tick_count++;
        server->game->timer.last_tick = timer.current_tick;
    }
}

int run_server(server_t *server)
{
    int ret = 0;

    if (init_pollfds(server) != 0)
        return 84;
    init_game_timer(server->game);
    while (1) {
        ret = poll(server->poll_fds, server->nb_fds,
            (int)(server->game->timer.tick_interval * 1000));
        if (ret < 0) {
            perror("poll");
            break;
        }
        handle_new_connections(server);
        handle_clients_io(server);
        handle_tick(server);
    }
    return 0;
}
