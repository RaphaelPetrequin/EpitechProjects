/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** check_team_win
*/

#include "game.h"
#include "server.h"

int check_scores_and_alives(int scores[], int alive_teams[], int team_count,
    bool force_end)
{
    int nb_alive_teams = 0;
    int id_alive_teams = -1;

    for (int i = 0; i < team_count; i++) {
        if (scores[i] >= REQUIRED_SCORE && alive_teams[i] == 1) {
            return i;
        }
    }
    if (!force_end)
        return -1;
    for (int i = 0; i < team_count; i++) {
        if (alive_teams[i] == 1) {
            nb_alive_teams++;
            id_alive_teams = i;
        }
    }
    if (nb_alive_teams == 1)
        return id_alive_teams;
    return -1;
}

int check_team_win(server_t *server, bool force_end)
{
    int scores[server->game->team_count];
    int alive_teams[server->game->team_count];
    player_t *players = server->game->players;

    for (int i = 0; i < server->game->team_count; i++) {
        scores[i] = 0;
        alive_teams[i] = 0;
    }
    while (players != NULL) {
        if (players->team == NULL || players->alive == false) {
            players = players->next;
            continue;
        }
        alive_teams[players->team->id] = 1;
        if (players->level >= MAX_LEVEL)
            scores[players->team->id]++;
        players = players->next;
    }
    return check_scores_and_alives(scores, alive_teams,
        server->game->team_count, force_end);
}
