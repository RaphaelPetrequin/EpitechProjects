/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** parser_function
*/

#include "argument_parser.h"
#include "server.h"

int parse_uint_values(int *i, char **argv, server_t *server,
    size_t *dest)
{
    int val = 0;

    if (argv[*i + 1] == NULL) {
        fprintf(stderr, "Error: Missing value for %s\n", argv[*i]);
        return 84;
    }
    val = atoi(argv[*i + 1]);
    if (val <= 0) {
        fprintf(stderr, "Negative value for %s\n", argv[*i]);
        return 84;
    }
    *dest = (size_t)val;
    if (*dest <= 0) {
        fprintf(stderr, "Error: Invalid number for %s\n", argv[*i]);
        return 84;
    }
    (*i)++;
    return 0;
}
