/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_frequency
*/

#include "argument_parser.h"

int parse_frequency(int *i, char **argv, server_t *server)
{
    return parse_uint_values(i, argv, server,
        &server->game->timer.frequency);
}
