/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_connect_nbr
*/

#include "server_command.h"

#include "server.h"
#include "server_command.h"
#include "team.h"
#include <string.h>

static int count_team_eggs(server_t *server, const char *team_name)
{
    int count = 0;
    egg_t *egg = server->game->eggs;

    while (egg) {
        if (egg->team && egg->team->name &&
            safe_strcmp(egg->team->name, team_name) == 0)
            count++;
        egg = egg->next;
    }
    return count;
}

static bool run_connect_nbr(server_t *server, client_t *client, char **params)
{
    team_t *team = client->player->team;
    int available_slots = 0;
    char buffer[256];

    (void)params;
    if (team)
        available_slots = (team->slots - team->current_players)
                        + count_team_eggs(server, team->name);
    snprintf(buffer, sizeof(buffer), "%d\n", available_slots);
    dprintf(client->fd, "%d\n", available_slots > 0 ? available_slots : 0);
    log_server("Client %d requested connect nbr: %d available slots\n",
        client->fd, available_slots);
    return true;
}

serv_command_t *get_connect_nbr_command(void)
{
    static serv_command_t cmd_connect_nbr = {
        .get_delay = get_delay_generic,
        .run = run_connect_nbr,
        .delay = CONNECT_NBR_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_connect_nbr;
}
