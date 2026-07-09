/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** register_in_team_client
*/

#include "client.h"
#include "server.h"
#include "gui_command.h"
#include "server_command.h"

#include <fcntl.h>
#include <stdbool.h>

/*@brief
* Check if a team name is allowed.
* @param server The server instance.
* @param team_name The team name to check.
* @return true if the team name is allowed, false otherwise.
*/
static bool is_team_allowed(server_t *server, const char *team_name)
{
    if (!server->game->teams || !team_name)
        return false;
    for (size_t i = 0; server->game->teams[i] &&
        server->game->teams[i]->name != NULL; i++) {
        if (safe_strcmp(server->game->teams[i]->name, team_name) == 0 &&
            server->game->teams[i]->current_players <
            server->game->teams[i]->slots) {
            return true;
        }
    }
    return false;
}

/**
 * @brief
 * Selects a valid team from the server's teams based on the team name.
 * @param server The server instance.
 * @param team_name The name of the team to select.
 * @return A pointer to the selected team.
 * @note If the team name is not found, the function exits with an error code.
 */
static team_t *select_valid_team(server_t *server,
    const char *team_name)
{
    for (size_t i = 0; server->game->teams[i]->name != NULL; i++) {
        if (safe_strcmp(server->game->teams[i]->name, team_name) == 0) {
            server->game->teams[i]->current_players++;
            return server->game->teams[i];
        }
    }
    exit(84);
}

/*@brief
* Handles a GUI connection request from a client.
* If the client is not already authenticated, it sets the
* client as a GUI client and marks it as authenticated.
* Otherwise, it sends an error message.
*/
static void handle_gui_connection(server_t *server, client_t *client, int fd)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "logs/server/gui/%d.log", fd);
    client->is_gui = true;
    client->authenticated = true;
    client->log_fd = open(buffer, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    log_server("GUI client %d authenticated\n", fd);
    get_map_size_command()->run(server, client, NULL);
    get_time_command()->run(server, client, NULL);
    get_map_content_command()->run(server, client, NULL);
    get_all_teams_command()->run(server, client, NULL);
    send_all_eggs_layed(server, client);
    send_all_connected_players(server, client);
}

static bool place_player_on_egg(server_t *server, client_t *client)
{
    egg_t *egg = server->game->eggs;
    int egg_amount = 0;
    int selected_egg = 0;
    char buffer[256];

    for (; egg; egg = egg->next)
        egg_amount += egg->team == client->player->team ? 1 : 0;
    if (egg_amount == 0)
        return false;
    selected_egg = rand() % egg_amount;
    egg = server->game->eggs;
    for (int i = 0; i < selected_egg && egg; i++) {
        i -= egg->team != client->player->team ? 1 : 0;
        egg = egg->next;
    }
    client->player->x = (size_t)egg->x;
    client->player->y = (size_t)egg->y;
    snprintf(buffer, sizeof(buffer), "ebo #%d\n", egg->id);
    send_to_all_gui(server, buffer);
    return true;
}

static void send_player_stats(server_t *server, client_t *client)
{
    char buffer[256];
    char bufferinv[256];
    char bufferfilename[256];

    snprintf(bufferfilename, sizeof(bufferfilename),
        "logs/server/player/%s_%d.log",
        client->player->team->name, client->player->id);
    client->log_fd = open(bufferfilename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    snprintf(buffer, sizeof(buffer), "plv #%d %d\n",
        client->player->id, client->player->level);
    send_to_all_gui(server, buffer);
    send_to_all_gui(server, get_inv_gui_format(client, bufferinv));
}

static void notify_player_connection(server_t *server, client_t *client)
{
    char buffer[256];
    int fd = client->fd;

    dprintf(fd, "%d\n%ld %ld\n", client->player->team->slots
        - client->player->team->current_players,
        server->game->map->width, server->game->map->height);
    snprintf(buffer, sizeof(buffer), "pnw %d %zu %zu %d %d %s\n",
        client->player->id, client->player->x, client->player->y,
        client->player->orientation, client->player->level,
        client->player->team->name);
    send_to_all_gui(server, buffer);
    log_server("Client %d joined team '%s' %d slots remaining\n",
        fd, client->player->team->name,
        client->player->team->slots - client->player->team->current_players);
    send_player_stats(server, client);
}

/*@brief
* Handles a team connection request from a client.
* If the team name is valid, the client is authenticated.
* Otherwise, an error message is sent.
*/
static void handle_team_connection(server_t *server, client_t *client,
    int fd, const char *team_name)
{
    if (is_team_allowed(server, team_name)) {
        client->player->team = select_valid_team(server, team_name);
        if (place_player_on_egg(server, client) == false) {
            send_message(client, "ko\n");
            log_server("Client %d could not be placed on an egg\n", fd);
            return;
        }
        client->authenticated = true;
        notify_player_connection(server, client);
    } else {
        send_message(client, "ko\n");
        log_server("Client %d sent invalid team name: '%s'\n", fd, team_name);
    }
}

void authenticate_client(server_t *server, client_t *client, int fd,
    const char *team_name)
{
    if (safe_strcmp(team_name, GRAPHIC_TEAM_NAME) == 0) {
        handle_gui_connection(server, client, fd);
    } else {
        handle_team_connection(server, client, fd, team_name);
    }
}
