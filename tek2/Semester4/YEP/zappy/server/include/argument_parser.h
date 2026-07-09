/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** argument_parser.h
*/

#ifndef ARGUMENT_PARSER_H
    #define ARGUMENT_PARSER_H

    #include "server.h"
    #include <stddef.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <stdbool.h>

    #define TEAM_RESERVED_ERROR "Error: Team name '%s' is reserved\n"

typedef int (*parser_func_t)(int *i, char **argv, server_t *server);

extern parser_func_t serv_command_table[];
extern const char *command_names[];

extern const size_t command_count;

int parse_arguments(int argc, char **argv, server_t *server);
int parse_uint_values(int *i, char **argv, server_t *server,
    size_t *dest);
int parse_bool_values(int *i, char **argv, server_t *server, bool *flag);

int parse_port(int *i, char **argv, server_t *server);
int parse_height(int *i, char **argv, server_t *server);
int parse_width(int *i, char **argv, server_t *server);
int parse_clients_nb(int *i, char **argv, server_t *server);
int parse_frequency(int *i, char **argv, server_t *server);
int parse_game_duration(int *i, char **argv, server_t *server);

int parse_auto_start(int *i, char **argv, server_t *server);
int parse_display_eggs(int *i, char **argv, server_t *server);
int parse_no_die(int *i, char **argv, server_t *server);
int parse_no_verbose(int *i, char **argv, server_t *server);
int parse_help(int *i, char **argv, server_t *server);

int parse_team_names(int *i, char **argv, server_t *server);

#endif // ARGUMENT_PARSER_H
