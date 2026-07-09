/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** tile_content_command
*/

#include "gui_command.h"
#include "enum/resource.h"
#include "my.h"

static void run_tile_content(server_t *server, client_t *client,
    char **params)
{
    int x = -1;
    int y = -1;
    char *tile_content = NULL;

    if (safe_atoi(params[1], &x) == false ||
        safe_atoi(params[2], &y) == false) {
        send_message(client, "ko\n");
        return;
    }
    (void)client;
    tile_content = get_tile_string(server, x, y);
    if (tile_content == NULL) {
        send_message(client, "ko\n");
    } else {
        send_message(client, tile_content);
    }
    my_free(tile_content);
}

gui_command_t *get_tile_content_command(void)
{
    static gui_command_t cmd_tile_content = {
        .run = run_tile_content,
        .run_all_gui = run_for_all_gui,
        .params_count = 2,
        .params_check = check_gui_command_params
    };

    return &cmd_tile_content;
}
