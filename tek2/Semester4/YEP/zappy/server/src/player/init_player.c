/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** init_player
*/

#include "server.h"
#include "client.h"
#include "player.h"
#include "my.h"

void init_player(player_t *player, int id, int x, int y)
{
    if (!player)
        return;
    player->id = id;
    player->x = (size_t)x;
    player->y = (size_t)y;
    player->team = NULL;
    player->orientation = rand() % 4;
    player->level = DEFAULT_LEVEL;
    for (int i = 0; i < RESOURCES; i++) {
        player->inv[i] = 0;
    }
    player->inv[0] = DEFAULT_LIFE_UNITS;
    player->alive = 1;
    player->current_life_consumption = 0;
    player->is_incanting = false;
    player->i_progress = 0;
    player->next = NULL;
}
