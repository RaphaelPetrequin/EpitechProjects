/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** server.h
*/

#ifndef SERVER_H
    #define SERVER_H

    #include <poll.h>
    #include <errno.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/time.h>
    #include <time.h>
    #include <stdbool.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>

    #include "client.h"
    #include "team.h"
    #include "map.h"
    #include "enum/resource.h"
    #include "game.h"
    #include "sender.h"

    #define BUFFER_SIZE 1024
    #define IP_CMD "ip addr show | grep inet"
    #define GREP_CMD "grep -v '127.0.0.1' | grep -v '::1' | grep -v 'inet6'"
    #define CUT_CMD "cut -d'/' -f1"

    #define GRAPHIC_TEAM_NAME "GRAPHIC"

    #define RESOURCE_REGEN_TIME 20

typedef struct server_s {
    int log_fd;
    int log_fd_err;
    bool no_verbose;

    int socket_fd;
    struct pollfd *poll_fds;
    nfds_t nb_fds;
    size_t port;
    size_t clients_nb;
    client_t *clients;

    game_t *game;
} server_t;

void init_server(server_t *server);
int setup_server_socket(server_t *server);
void free_server(server_t *server);

void display_help(void);
void signal_handler(int signum);
void atexit_handler(void);

server_t *get_server_instance(void);
int run_server(server_t *server);

void handle_winner(server_t *server, int team_winner, bool force_end);

#endif // SERVER_H
