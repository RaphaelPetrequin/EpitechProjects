/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** init_team
*/

#include "team.h"
#include "my.h"

team_t *init_team(const char *name, int max_slots, int id)
{
    team_t *team = my_malloc(sizeof(team_t));

    team->id = id;
    team->name = strdup(name);
    team->current_players = 0;
    team->dead_players = 0;
    team->slots = max_slots;
    return team;
}
