/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parse_display_eggs
*/

#include "argument_parser.h"

int parse_display_eggs(int *i, char **argv, server_t *server)
{
    return parse_bool_values(i, argv, server, &server->game->display_eggs);
}
