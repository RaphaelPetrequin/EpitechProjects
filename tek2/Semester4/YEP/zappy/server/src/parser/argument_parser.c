/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** argument_parser
*/

#include "argument_parser.h"
#include "server.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const size_t command_count = 12;
const char *command_names[12];
parser_func_t serv_command_table[12];

static void init_argument_flags(void)
{
    command_names[0] = "-p";
    command_names[1] = "-x";
    command_names[2] = "-y";
    command_names[3] = "-c";
    command_names[4] = "-n";
    command_names[5] = "-f";
    command_names[6] = "--auto-start";
    command_names[7] = "--help";
    command_names[8] = "--display-eggs";
    command_names[9] = "--game_duration";
    command_names[10] = "--no-die";
    command_names[11] = "--no-verbose";
}

static void init_argument_function(void)
{
    serv_command_table[0] = parse_port;
    serv_command_table[1] = parse_width;
    serv_command_table[2] = parse_height;
    serv_command_table[3] = parse_clients_nb;
    serv_command_table[4] = parse_team_names;
    serv_command_table[5] = parse_frequency;
    serv_command_table[6] = parse_auto_start;
    serv_command_table[7] = parse_help;
    serv_command_table[8] = parse_display_eggs;
    serv_command_table[9] = parse_game_duration;
    serv_command_table[10] = parse_no_die;
    serv_command_table[11] = parse_no_verbose;
}

void init_argument_table(void)
{
    for (size_t i = 0; i < command_count; i++) {
        serv_command_table[i] = NULL;
        command_names[i] = NULL;
    }
    init_argument_flags();
    init_argument_function();
}

int check_current_argument(int *i, char **argv, server_t *server)
{
    for (size_t j = 0; j < command_count; j++) {
        if (argv[*i] != NULL && safe_strcmp(argv[*i], command_names[j]) == 0) {
            return serv_command_table[j](i, argv, server);
        }
    }
    fprintf(stderr, "Error: Unknown argument %s\n", argv[*i]);
    return 84;
}

int parse_arguments(int argc, char **argv, server_t *server)
{
    int i = 1;

    init_argument_table();
    for (; i < argc; i++) {
        if (check_current_argument(&i, argv, server) != 0)
            return 84;
    }
    if (server->port == 0 || server->game->map->width == 0 ||
        server->game->map->height == 0 || server->clients_nb == 0 ||
        server->game->timer.frequency == 0 || server->game->teams == NULL) {
        fprintf(stderr, "Error: Missing required arguments\n");
        return 84;
    }
    for (int i = 0; server->game->teams[i] != NULL; i++) {
        server->game->teams[i]->current_players = 0;
        server->game->teams[i]->slots = (int)server->clients_nb;
    }
    return 0;
}
