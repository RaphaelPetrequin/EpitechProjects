/*
** EPITECH PROJECT, 2024
** panoramix
** File description:
** .h
*/

#ifndef CLIENT_H
    #define CLIENT_H

    #include <poll.h>
    #include <errno.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/time.h>
    #include <time.h>

    #include "player.h"

    #define MAX_CLIENTS 256
    #define MAX_COMMANDS 10
    #define BUFFER_SIZE 1024

typedef struct server_s server_t;

typedef struct client_s {
    int fd;
    int log_fd;
    int is_gui;
    int authenticated;
    char *cmd[MAX_COMMANDS + 1];
    struct client_s *next;
    player_t *player;
    int awaiting_count;
} client_t;

// Client handling
void accept_new_client(server_t *server);
void authenticate_client(server_t *server, client_t *client, int fd,
    const char *team_name);

void remove_used_command(client_t *client);
void handle_client_input(server_t *server, int i);
void remove_client(server_t *server, int i);
client_t *find_client_by_fd(client_t *clients, int fd);

void exec_client_command(server_t *server, client_t *client, int fd);

#endif
