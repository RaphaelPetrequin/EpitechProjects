/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** handle_winner
*/

#include "server.h"

void handle_winner(server_t *server, int team_winner, bool force_end)
{
    char buffer[256];
    char *team_name = NULL;

    if (force_end)
        printf("Forcing end of the game.\n");
    if ((team_winner == -1 && force_end == false) || server->game->game_ended)
        return;
    if (team_winner < 0)
        team_name = "Nobody";
    else
        team_name = server->game->teams[team_winner]->name;
    printf("Team %s won the game!\n", team_name);
    server->game->game_ended = true;
    snprintf(buffer, sizeof(buffer), "seg %s\n", team_name);
    send_to_all_gui(server, buffer);
    log_server("Team %s won the game!\n", team_name);
}
