/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** log_server
*/

#include "server.h"

#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <stdarg.h>
#include <string.h>

static void log_with_printf(const char *message, va_list args)
{
    vfprintf(stderr, message, args);
}

void log_server_err(const char *message, ...)
{
    server_t *server = get_server_instance();
    va_list args;

    if (server == NULL || server->log_fd_err < 0 || message == NULL) {
        return;
    }
    va_start(args, message);
    if (vdprintf(server->log_fd_err, message, args) < 0) {
        fprintf(stderr, "Error sending log to fd %d: %s\n",
            server->log_fd_err, strerror(errno));
    }
    va_end(args);
    if (!server->no_verbose) {
        va_start(args, message);
        log_with_printf(message, args);
        va_end(args);
    }
}
