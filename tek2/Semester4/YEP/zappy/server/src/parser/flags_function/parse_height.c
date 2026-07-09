/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_height
*/

#include "argument_parser.h"

int parse_height(int *i, char **argv, server_t *server)
{
    int retval = parse_uint_values(i, argv, server,
        &server->game->map->height);

    if (retval == 0 &&
        (server->game->map->height < 10 || server->game->map->height > 42)) {
        fprintf(stderr, "Height must be between 10 and 42.\n");
        return 84;
    }
    return retval;
}
