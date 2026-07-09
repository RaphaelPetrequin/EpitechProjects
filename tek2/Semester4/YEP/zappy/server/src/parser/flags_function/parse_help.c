/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_help
*/

#include "argument_parser.h"

int parse_help(int *i, char **argv, server_t *server)
{
    return parse_bool_values(i, argv, server,
        &server->game->display_help);
}
