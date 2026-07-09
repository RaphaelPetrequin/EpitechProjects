/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_width
*/

#include "argument_parser.h"

int parse_width(int *i, char **argv, server_t *server)
{
    int retval = parse_uint_values(i, argv, server,
        &server->game->map->width);

    if (retval == 0 && (server->game->map->width < 10 ||
        server->game->map->width > 42)) {
        fprintf(stderr, "Width must be between 10 and 42.\n");
        return 84;
    }
    return retval;
}
