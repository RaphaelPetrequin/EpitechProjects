/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** update_game_timer
*/

#include "game.h"


static double current_time_sec(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1e6;
}

void update_game_timer(game_t *game)
{
    game->timer.current_tick = current_time_sec();
}
