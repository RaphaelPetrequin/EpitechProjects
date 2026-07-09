/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_game_duration
*/

#include "argument_parser.h"

int parse_game_duration(int *i, char **argv, server_t *server)
{
    size_t value = 0;
    int retval = parse_uint_values(i, argv, server, &value);

    server->game->timer.game_duration = (int)value;
    return retval;
}
