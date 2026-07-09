/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** bool_parser_function
*/

#include "argument_parser.h"

int parse_bool_values(int *i, char **argv, server_t *server, bool *flag)
{
    if (argv[*i + 1] == NULL)
        *flag = true;
    if (safe_strcmp(argv[*i + 1], "true") == 0 ||
        safe_strcmp(argv[*i + 1], "on") == 0)
        *flag = true;
    else if (safe_strcmp(argv[*i + 1], "false") == 0 ||
        safe_strcmp(argv[*i + 1], "off")
        == 0)
        *flag = false;
    else {
        fprintf(stderr, "Error: Invalid value '%s' for %s\n",
            argv[*i + 1], argv[*i]);
        return -1;
    }
    (*i)++;
    return 0;
}
