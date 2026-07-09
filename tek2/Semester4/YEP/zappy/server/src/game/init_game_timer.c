/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** init_game_timer
*/

#include "game.h"

void init_game_timer(game_t *game)
{
    game->timer.tick_interval = 1.0 /
        (double)game->timer.frequency;
    game->timer.last_tick = 0.0;
    update_game_timer(game);
}
