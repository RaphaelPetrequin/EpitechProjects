/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** player
*/

#ifndef PLAYER_H
    #define PLAYER_H

    #include "team.h"
    #include "enum/resource.h"
    #include "enum/orientation.h"

    #include <stdbool.h>
    #include <stddef.h>
    #include <unistd.h>

    #define DEFAULT_LIFE_UNITS 10
    #define DEFAULT_LEVEL 1
    #define LIFE_MAX_CONSUMPTION 126

typedef struct player_s {
    int id;
    size_t x;
    size_t y;
    orientation_t orientation;
    int level;
    int inv[RESOURCES];
    int current_life_consumption;
    bool alive;
    bool is_incanting;
    int i_progress;
    team_t *team;

    struct player_s *next;
} player_t;

void init_player(player_t *player, int fd, int x, int y);
void free_player(player_t *player);

player_t *add_player(player_t *players, player_t *new_player);

#endif
