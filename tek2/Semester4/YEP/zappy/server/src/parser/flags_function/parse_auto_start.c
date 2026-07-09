/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_auto_start
*/

#include "argument_parser.h"

int parse_auto_start(int *i, char **argv, server_t *server)
{
    return parse_bool_values(i, argv, server, &server->game->auto_start);
}
