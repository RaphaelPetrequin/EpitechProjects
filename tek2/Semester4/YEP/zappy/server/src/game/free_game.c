/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** free_game
*/

#include "my.h"
#include "game.h"
#include "team.h"

static void free_eggs(game_t *game)
{
    egg_t *current;
    egg_t *next;

    if (!game || !game->eggs)
        return;
    current = game->eggs;
    while (current) {
        next = current->next;
        my_free(current);
        current = next;
    }
}

void free_players(game_t *game)
{
    player_t *next_player;

    while (game->players) {
        next_player = game->players->next;
        free_player(game->players);
        game->players = next_player;
    }
}

void free_game(game_t *game)
{
    if (game == NULL)
        return;
    my_free_fnct((void **)&game->map, free_map);
    if (game->teams) {
        for (size_t i = 0; game->teams[i]; i++) {
            free_team(game->teams[i]);
        }
        my_free(game->teams);
    }
    free_players(game);
    free_eggs(game);
    my_free(game);
}
