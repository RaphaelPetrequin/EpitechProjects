/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_forward
*/

#include "server_command.h"
#include "gui_command.h"
#include "enum/orientation.h"
#include "player.h"
#include "client.h"

static void notify_gui_forward(server_t *server, client_t *client)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "ppo #%d %zu %zu %d\n",
        client->player->id, client->player->x, client->player->y,
        client->player->orientation);
    send_to_all_gui(server, buffer);
}

static void move_north(player_t *player, size_t width, size_t height)
{
    (void)width;
    if (player->y == 0)
        player->y = height - 1;
    else
        player->y -= 1;
}

static void move_east(player_t *player, size_t width, size_t height)
{
    (void)height;
    player->x = (player->x + 1) % width;
}

static void move_south(player_t *player, size_t width, size_t height)
{
    (void)width;
    player->y = (player->y + 1) % height;
}

static void move_west(player_t *player, size_t width, size_t height)
{
    (void)height;
    if (player->x == 0)
        player->x = width - 1;
    else
        player->x -= 1;
}

static void move_player_forward(server_t *server, player_t *player)
{
    size_t width = server->game->map->width;
    size_t height = server->game->map->height;
    static move_func_t move_funcs[] = {
        move_north,
        move_east,
        move_south,
        move_west
    };

    if (player->orientation >= 1 && player->orientation <= 4)
        move_funcs[player->orientation - 1](player, width, height);
}

static bool run_forward(server_t *server, client_t *client, char **params)
{
    (void)params;
    move_player_forward(server, client->player);
    send_message(client, "ok\n");
    notify_gui_forward(server, client);
    log_server("Client %d moved forward to (%zu, %zu)\n",
        client->fd, client->player->x, client->player->y);
    return true;
}

serv_command_t *get_forward_command(void)
{
    static serv_command_t cmd_forward = {
        .get_delay = get_delay_generic,
        .run = run_forward,
        .delay = FORWARD_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_forward;
}
