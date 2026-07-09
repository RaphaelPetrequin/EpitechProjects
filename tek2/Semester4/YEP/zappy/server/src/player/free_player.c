/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** free_player
*/

#include "server.h"
#include "client.h"
#include "my.h"

void free_player(player_t *player)
{
    my_free(player);
}
