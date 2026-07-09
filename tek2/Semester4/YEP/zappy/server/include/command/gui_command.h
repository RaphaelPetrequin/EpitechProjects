/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** server_command
*/

#ifndef GUI_COMMAND_H
    #define GUI_COMMAND_H

    #include "server.h"
    #include "client.h"

    #define UNKNOWN_COMMAND "suc\n"
    #define INVALID_PARAM "sbp\n"

    #pragma region client_side

/*@brief
 * Structure representing a command in the Zappy server.
 * It contains a function pointer to get the delay of the command,
 * a function pointer to run the command, and an integer for the delay.
 *
 * The `get_delay` function returns the delay for the command,
 * while the `run` function executes the command
*/
typedef struct gui_command_s {
    void (*run)(server_t *server, client_t *client,
        char **params);
    void (*run_all_gui)(struct gui_command_s *self,
        server_t *server, char **params);
    bool (*params_check)(struct gui_command_s *self, client_t *client,
        char **params);
    int params_count;
} gui_command_t;

// Shared functions
bool check_gui_command_params(gui_command_t *self, client_t *client,
    char **command_content);
void run_for_all_gui(gui_command_t *self, server_t *server,
    char **params);

// Command functions
gui_command_t *get_map_size_command(void);
gui_command_t *get_tile_content_command(void);
gui_command_t *get_map_content_command(void);
gui_command_t *get_all_teams_command(void);
gui_command_t *get_player_position_command(void);
gui_command_t *get_player_level_command(void);
gui_command_t *get_player_inventory_command(void);
gui_command_t *get_time_command(void);
gui_command_t *get_update_time_command(void);

extern gui_command_t *(*gui_commands[])(void);
extern const char *gui_commands_names[];

gui_command_t *select_gui_command(const char *command);
void send_to_all_gui(server_t *server, const char *message);
char *get_inv_gui_format(client_t *client, char *buffer);

    #pragma endregion



    #pragma region server_side
// Those command are Server Side
void send_all_eggs_layed(server_t *server, client_t *client);
void send_egg_layed(server_t *server, client_t *client, int egg_id);
void send_all_connected_players(server_t *server, client_t *client);

    #pragma endregion

#endif // GUI_COMMAND_H
