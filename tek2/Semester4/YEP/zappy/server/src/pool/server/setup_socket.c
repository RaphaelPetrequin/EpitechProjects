/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** setup_socket
*/

#include "server.h"

static int create_socket(void)
{
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd < 0) {
        perror("socket");
        return -1;
    }
    return socket_fd;
}

static int set_socket_options(int socket_fd)
{
    int opt = 1;

    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))
        < 0) {
        perror("setsockopt");
        return -1;
    }
    return 0;
}

static int bind_socket(int socket_fd, size_t port)
{
    struct sockaddr_in address;

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons((uint16_t)port);
    if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        return -1;
    }
    return 0;
}

static int listen_socket(int socket_fd)
{
    if (listen(socket_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        return -1;
    }
    return 0;
}

int setup_server_socket(server_t *server)
{
    int socket_fd;

    socket_fd = create_socket();
    if (socket_fd < 0)
        return 84;
    if (set_socket_options(socket_fd) < 0) {
        close(socket_fd);
        return 84;
    }
    if (bind_socket(socket_fd, server->port) < 0) {
        close(socket_fd);
        return 84;
    }
    if (listen_socket(socket_fd) < 0) {
        close(socket_fd);
        return 84;
    }
    server->socket_fd = socket_fd;
    return 0;
}
