/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** init_game
*/

#include "game.h"

static void init_default_game_timer(game_t *game)
{
    game->timer.frequency = 100;
    game->timer.last_tick = 0.0;
    game->timer.tick_interval = 1.0 / (double)game->timer.frequency;
    game->timer.tick_count = 0;
    game->timer.game_duration = -1;
}

void init_game(game_t *game)
{
    if (!game)
        return;
    game->auto_start = false;
    game->display_eggs = false;
    game->no_die = false;
    game->game_ended = false;
    game->display_help = false;
    game->team_count = 0;
    game->next_player_id = 1;
    game->next_egg_id = 1;
    game->teams = NULL;
    game->players = NULL;
    game->eggs = NULL;
    init_default_game_timer(game);
    game->map = init_empty_map();
}
