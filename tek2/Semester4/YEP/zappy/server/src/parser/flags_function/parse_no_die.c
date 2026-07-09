/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_no_die
*/

#include "argument_parser.h"

int parse_no_die(int *i, char **argv, server_t *server)
{
    return parse_bool_values(i, argv, server, &server->game->no_die);
}
