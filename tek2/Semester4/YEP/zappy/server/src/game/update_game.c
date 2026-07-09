/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** update_game
*/

#include "server.h"
#include "client.h"
#include "gui_command.h"
#include "my.h"
#include "server_command.h"

static bool can_execute_command(serv_command_t *cmd, client_t *client)
{
    if (cmd->get_delay(cmd) > client->awaiting_count) {
        client->awaiting_count++;
        return false;
    }
    return true;
}

static bool execute_ia_command(server_t *server, client_t *client,
    serv_command_t *cmd, char **command_content)
{
    bool result = true;

    if (can_execute_command(cmd, client) == false)
        return false;
    log_server("Client %d asked command: %s\n",
        client->fd, client->cmd[0]);
    if (client->player->is_incanting && safe_strcmp(client->cmd[0],
        "Incantation") != 0) {
        send_message(client, "ko\n");
        return false;
    }
    client->awaiting_count = 0;
    if (cmd->params_check(cmd, client, command_content))
        result = cmd->run(server, client, command_content);
    else
        send_message(client, "ko\n");
    if (result)
        log_server("Client %d executed command: %s\n",
            client->fd, client->cmd[0]);
    return result;
}

static void process_client_command(server_t *server, client_t *client)
{
    char **command_content = NULL;
    serv_command_t *cmd = NULL;

    if (!client->cmd[0])
        return;
    command_content = my_str_to_word_array(client->cmd[0], ' ');
    if (command_content == NULL || command_content[0] == NULL)
        log_server_err("Failed to parse command for client %d\n", client->fd);
    else {
        cmd = select_serv_command(command_content[0]);
    }
    if (!cmd) {
        log_server("Unknown command: %s for client %d\n",
            client->cmd[0], client->fd);
        send_message(client, "ko\n");
        return;
    } else if (execute_ia_command(server, client, cmd, command_content))
        remove_used_command(client);
    my_free_tab(command_content, -1);
}

static void update_ia_command(server_t *server)
{
    for (client_t *client = server->clients; client; client = client->next) {
        if (client->fd >= 0 && !client->is_gui && client->player->alive &&
            client->authenticated) {
            process_client_command(server, client);
        }
    }
}

static void notify_death(server_t *server, client_t *client)
{
    char buffer[256];

    send_message(client, "dead\n");
    snprintf(buffer, sizeof(buffer), "pdi #%d\n", client->player->id);
    send_to_all_gui(server, buffer);
    log_server("Client %d died at (%zu, %zu)\n",
        client->fd, client->player->x, client->player->y);
}

static void update_ia_lifes(server_t *server)
{
    client_t *client = server->clients;
    char bufferinv[256];

    for (; client != NULL; client = client->next) {
        if (client->fd < 0 || client->is_gui || !client->player->alive)
            continue;
        client->player->current_life_consumption++;
        if (client->player->current_life_consumption >= LIFE_MAX_CONSUMPTION) {
            client->player->current_life_consumption = 0;
            send_to_all_gui(server, get_inv_gui_format(client, bufferinv));
            client->player->inv[0]--;
        }
        if (client->player->inv[0] < 0 && client->player->alive == true) {
            client->player->alive = false;
            notify_death(server, client);
            remove_client(server, client->fd);
        }
    }
}

void update_game(server_t *server)
{
    int team_winner = -1;

    if (!server)
        return;
    if (timer_game_end(server->game)) {
        printf("Game duration reached. Ending game.\n");
        team_winner = check_team_win(server, true);
        handle_winner(server, team_winner, true);
        exit(0);
    }
    if (server->game->timer.tick_count % RESOURCE_REGEN_TIME == 0) {
        regenerate_resources(server);
    }
    if (server->game->no_die == false)
        update_ia_lifes(server);
    update_ia_command(server);
    team_winner = check_team_win(server, false);
    handle_winner(server, team_winner, false);
}
