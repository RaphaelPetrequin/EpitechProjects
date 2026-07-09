/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** server.h
*/

#ifndef GAME_H
    #define GAME_H

    #include <poll.h>
    #include <errno.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/time.h>
    #include <time.h>
    #include <stdbool.h>
    #include <sys/socket.h>

    #include "client.h"
    #include "team.h"
    #include "map.h"
    #include "enum/resource.h"

    #define BUFFER_SIZE 1024

    #define GRAPHIC_TEAM_NAME "GRAPHIC"

    #define RESOURCE_REGEN_TIME 20
    #define MAX_LEVEL 8
    #define REQUIRED_SCORE 6

typedef struct egg_s {
    int id;
    size_t x;
    size_t y;
    struct egg_s *next;
    team_t *team;
} egg_t;

typedef struct s_timer_s {
    size_t frequency;
    double last_tick;
    double current_tick;
    double tick_interval;
    int tick_count;
    int game_duration;
} s_timer_t;

typedef struct game_s {
    bool auto_start;
    bool display_eggs;
    bool no_die;
    bool game_ended;
    bool display_help;

    int team_count;
    int next_player_id;
    int next_egg_id;
    s_timer_t timer;
    map_t *map;
    team_t **teams;
    player_t *players;
    egg_t *eggs;
} game_t;

void init_game(game_t *game);
void free_game(game_t *game);

void update_game(server_t *server);
void init_game_timer(game_t *game);
void update_game_timer(game_t *game);
bool timer_game_end(game_t *game);

int check_team_win(server_t *server, bool force_end);

#endif // GAME_H
