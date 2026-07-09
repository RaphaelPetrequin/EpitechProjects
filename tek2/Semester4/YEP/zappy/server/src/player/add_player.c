/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** add_player
*/

#include "player.h"

player_t *add_player(player_t *players, player_t *new_player)
{
    player_t *current = players;

    while (current && current->next) {
        current = current->next;
    }
    if (current == NULL) {
        return new_player;
    }
    current->next = new_player;
    return players;
}
