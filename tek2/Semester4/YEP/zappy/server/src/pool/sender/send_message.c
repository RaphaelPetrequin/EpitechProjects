/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** send_message
*/

#include "server.h"

#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <sys/socket.h>

static void write_all(int fd, const char *message)
{
    size_t total = 0;
    size_t length = strlen(message);
    ssize_t sent;

    while (total < length) {
        sent = write(fd, message + total, length - total);
        if (sent <= 0) {
            log_server_err("Error sending message to fd %d: %s\n",
                fd, strerror(errno));
            break;
        }
        total += (size_t)sent;
    }
}

static void write_in_logs(client_t *client, const char *message)
{
    if (client && client->log_fd != -1) {
        write_all(client->log_fd, message);
    }
}

void send_message(client_t *client, const char *message)
{
    if (!client || !message) {
        fprintf(stderr, "Error: Invalid client or message.\n");
        return;
    }
    write_all(client->fd, message);
    write_in_logs(client, message);
    if (!client->is_gui && strlen(message) == 3) {
        log_server("Sent to client %d: %s", client->fd, message);
    }
}
