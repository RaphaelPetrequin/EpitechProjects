/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_port
*/

#include "argument_parser.h"

int parse_port(int *i, char **argv, server_t *server)
{
    int retval = parse_uint_values(i, argv, server, &server->port);

    if (retval == 0 && (server->port < 1024 || server->port > 65535)) {
        fprintf(stderr, "Error: port must be between 1024 and 65535\n");
        return 84;
    }
    return retval;
}
