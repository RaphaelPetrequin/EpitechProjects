/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_no_die
*/

#include "argument_parser.h"

int parse_no_verbose(int *i, char **argv, server_t *server)
{
    server->no_verbose = true;
    (void)i;
    (void)argv;
    return 0;
}
