/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_clients_nb
*/

#include "argument_parser.h"

int parse_clients_nb(int *i, char **argv, server_t *server)
{
    return parse_uint_values(i, argv, server, &server->clients_nb);
}
