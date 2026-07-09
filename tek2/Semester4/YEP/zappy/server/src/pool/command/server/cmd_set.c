/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_set
*/

#include "server_command.h"
#include "enum/resource.h"
#include "gui_command.h"

static void notify_gui_pdr(server_t *server, client_t *client, int object_type)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "pdr #%d %d\n",
        client->player->id, object_type);
    send_to_all_gui(server, buffer);
}

static void notify_gui_bct(server_t *server, client_t *client)
{
    char buffer[256];
    size_t x = client->player->x;
    size_t y = client->player->y;

    snprintf(buffer, sizeof(buffer), "bct %ld %ld %d %d %d %d %d %d %d\n",
        x, y, server->game->map->cells[y][x].resources[FOOD],
        server->game->map->cells[y][x].resources[LINEMATE],
        server->game->map->cells[y][x].resources[DERAUMERE],
        server->game->map->cells[y][x].resources[SIBUR],
        server->game->map->cells[y][x].resources[MENDIANE],
        server->game->map->cells[y][x].resources[PHIRAS],
        server->game->map->cells[y][x].resources[THYSTAME]);
    send_to_all_gui(server, buffer);
}

static void notify_gui_set(server_t *server, client_t *client)
{
    char buffer[512];
    size_t x = client->player->x;
    size_t y = client->player->y;

    snprintf(buffer, sizeof(buffer), "pin #%d %ld %ld %d %d %d %d %d %d %d\n",
        client->player->id, x, y,
        client->player->inv[FOOD], client->player->inv[LINEMATE],
        client->player->inv[DERAUMERE], client->player->inv[SIBUR],
        client->player->inv[MENDIANE], client->player->inv[PHIRAS],
        client->player->inv[THYSTAME]);
    send_to_all_gui(server, buffer);
}

static int get_object_type(const char *object_name)
{
    for (int i = 0; i < RESOURCES; i++) {
        if (safe_strcmp(object_name, resource_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

static bool check_set_validity(server_t *server, client_t *client,
    char **params, int *object_type)
{
    if (!client->player->alive)
        return false;
    if (client->player->x >= server->game->map->width ||
        client->player->y >= server->game->map->height)
        return false;
    if (!params || !params[0] || !params[1])
        return false;
    *object_type = get_object_type(params[1]);
    if (*object_type == -1 || client->player->inv[*object_type] <= 0)
        return false;
    return true;
}

static bool run_set(server_t *server, client_t *client, char **params)
{
    int object_type;

    if (!check_set_validity(server, client, params, &object_type)) {
        send_message(client, "ko\n");
        return true;
    }
    client->player->inv[object_type]--;
    server->game->map->cells[client->player->y]
        [client->player->x].resources[object_type]++;
    send_message(client, "ok\n");
    notify_gui_set(server, client);
    notify_gui_bct(server, client);
    notify_gui_pdr(server, client, object_type);
    log_server("Player %d set %s at (%zu, %zu)\n",
        client->player->id, resource_names[object_type],
        client->player->x, client->player->y);
    return true;
}

serv_command_t *get_set_command(void)
{
    static serv_command_t cmd_set = {
        .get_delay = get_delay_generic,
        .run = run_set,
        .delay = SET_DELAY,
        .params_count = 1,
        .params_check = check_param_amount
    };

    return &cmd_set;
}
