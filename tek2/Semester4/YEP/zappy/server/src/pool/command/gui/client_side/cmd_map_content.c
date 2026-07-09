/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_map_content
*/

#include "sender.h"
#include "gui_command.h"
#include "my.h"

static void print_tile_content(server_t *server, size_t x, size_t y,
    client_t *client)
{
    char *tile_content = get_tile_string(server, (int)x, (int)y);

    if (tile_content) {
        send_message(client, tile_content);
    } else {
        send_message(client, "ko\n");
    }
    my_free(tile_content);
}

static void run_map_content(server_t *server, client_t *client,
    char **params)
{
    (void)params;
    (void)server;
    for (size_t x = 0; x < server->game->map->width; x++) {
        for (size_t y = 0; y < server->game->map->height; y++) {
            print_tile_content(server, x, y, client);
        }
    }
}

gui_command_t *get_map_content_command(void)
{
    static gui_command_t cmd_map_content = {
        .run = run_map_content,
        .run_all_gui = run_for_all_gui,
        .params_count = 0,
        .params_check = check_gui_command_params
    };

    return &cmd_map_content;
}
