/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** team
*/

#ifndef TEAM_H
    #define TEAM_H

typedef struct team_s {
    char *name;
    int id;
    int slots;
    int current_players;
    int dead_players;
} team_t;

team_t *init_team(const char *name, int max_slots, int id);
void free_team(team_t *team);

#endif
