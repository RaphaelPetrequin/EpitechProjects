/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** eggs_spawn
*/

#include "server.h"
#include "map.h"
#include "my.h"

static void add_new_egg(game_t *game, int egg_id, team_t *team)
{
    egg_t *new_egg = NULL;

    new_egg = my_malloc(sizeof(egg_t));
    new_egg->id = egg_id;
    new_egg->x = (size_t)(rand() % (int)game->map->width);
    new_egg->y = (size_t)(rand() % (int)game->map->height);
    new_egg->next = game->eggs;
    new_egg->team = team;
    game->eggs = new_egg;
}

void random_eggs_spawn(server_t *server)
{
    if (!server || !server->game || !server->game->teams) {
        log_server("Error: Server or game not initialized.\n");
        exit(84);
    }
    for (int i = 0; server->game->teams[i]; i++)
        for (int j = 0; j < server->game->teams[i]->slots; j++) {
            add_new_egg(server->game, server->game->next_egg_id,
                server->game->teams[i]);
            server->game->next_egg_id++;
            log_server("Egg %d spawned for team %s at (%zu, %zu)\n",
                server->game->next_egg_id - 1,
                server->game->teams[i]->name,
                server->game->eggs->x, server->game->eggs->y);
        }
}
