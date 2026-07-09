/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** team_parser_function
*/

#include "argument_parser.h"
#include "my.h"

static int count_teams_names(int *i, char **argv)
{
    int count = 0;

    if (argv[*i + 1] == NULL) {
        fprintf(stderr, "Error: Missing value for %s\n", argv[*i]);
        return -1;
    }
    for (int j = *i + 1; argv[j] != NULL && argv[j][0] != '-'; j++) {
        count++;
    }
    return count;
}

int parse_team_names(int *i, char **argv, server_t *server)
{
    int count = count_teams_names(i, argv);

    if (count <= 0)
        return 84;
    server->game->team_count = (size_t)count;
    server->game->teams = my_malloc(sizeof(team_t *) *
    (size_t)(count + 1));
    for (int j = 0; j < count; j++) {
        if (safe_strcmp(argv[*i + 1 + j], GRAPHIC_TEAM_NAME) == 0) {
            fprintf(stderr, TEAM_RESERVED_ERROR, GRAPHIC_TEAM_NAME);
            return 84;
        }
        server->game->teams[j] = init_team(argv[*i + 1 + j],
            (int)server->clients_nb, j);
    }
    server->game->teams[count] = NULL;
    (*i) += count;
    return 0;
}
