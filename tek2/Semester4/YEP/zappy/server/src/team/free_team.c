/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** free_team
*/

#include "team.h"
#include "my.h"

void free_team(team_t *team)
{
    my_free(team->name);
    my_free(team);
}
