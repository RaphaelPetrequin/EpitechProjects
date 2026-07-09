/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** timer_game_end
*/

#include "game.h"

bool timer_game_end(game_t *game)
{
    if (game->timer.game_duration <= 0)
        return false;
    if ((double)game->timer.tick_count * game->timer.tick_interval >=
        (double)game->timer.game_duration) {
        return true;
    }
    return false;
}
