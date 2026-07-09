/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** select_gui_command
*/

#include "server.h"
#include "gui_command.h"

static void init_gui_command_array(gui_command_t *(*commands[])(void))
{
    commands[0] = get_map_size_command;
    commands[1] = get_tile_content_command;
    commands[2] = get_map_content_command;
    commands[3] = get_all_teams_command;
    commands[4] = get_player_position_command;
    commands[5] = get_player_level_command;
    commands[6] = get_player_inventory_command;
    commands[7] = get_time_command;
    commands[8] = get_update_time_command;
}

static void init_gui_command_names(const char *command_names[])
{
    command_names[0] = "msz";
    command_names[1] = "bct";
    command_names[2] = "mct";
    command_names[3] = "tna";
    command_names[4] = "ppo";
    command_names[5] = "plv";
    command_names[6] = "pin";
    command_names[7] = "sgt";
    command_names[8] = "sst";
}

gui_command_t *select_gui_command(const char *command)
{
    static gui_command_t *(*gui_commands[10])(void) = {NULL};
    static const char *gui_command_names[10] = {NULL};

    if (gui_commands[0] == NULL)
        init_gui_command_array(gui_commands);
    if (gui_command_names[0] == NULL)
        init_gui_command_names(gui_command_names);
    for (size_t i = 0; gui_commands[i] && gui_command_names[i]; i++) {
        if (safe_strcmp(command, gui_command_names[i]) == 0) {
            return gui_commands[i]();
        }
    }
    log_server("Unknown command: %s\n", command);
    return NULL;
}
