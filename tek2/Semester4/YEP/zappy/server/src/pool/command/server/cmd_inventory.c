/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** cmd_inv
*/

#include "server_command.h"
#include "gui_command.h"
#include "enum/resource.h"
#include "server.h"
#include "client.h"

static void format_inventory(player_t *player, char *buffer, size_t buf_size)
{
    char tmp[256];

    buffer[0] = '\0';
    strncat(buffer, "[ ", buf_size - strlen(buffer) - 1);
    for (int i = 0; i < RESOURCES; i++) {
        snprintf(tmp, sizeof(tmp), "%s %d", resource_names[i], player->inv[i]);
        strncat(buffer, tmp, buf_size - strlen(buffer) - 1);
        if (i == RESOURCES - 1)
            strncat(buffer, " ]\n", buf_size - strlen(buffer) - 1);
        else
            strncat(buffer, ", ", buf_size - strlen(buffer) - 1);
    }
}

static bool run_inv(server_t *server, client_t *client, char **params)
{
    int id = client->player->id;
    player_t *player = client->player;
    char buffer[1024];

    log_server("Player %d requested inventory\n", id);
    format_inventory(player, buffer, sizeof(buffer));
    send_message(client, buffer);
    log_server("Player %d inventory: %s", id, buffer);
    return true;
}

serv_command_t *get_inventory_command(void)
{
    static serv_command_t cmd_inv = {
        .get_delay = get_delay_generic,
        .run = run_inv,
        .delay = INVENTORY_DELAY,
        .params_count = 0,
        .params_check = check_param_amount
    };

    return &cmd_inv;
}

// No need to notify GUI for inventory command
