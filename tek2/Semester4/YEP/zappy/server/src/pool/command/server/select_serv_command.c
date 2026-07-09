/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** select_serv_command
*/

#include "my.h"
#include "server.h"
#include "server_command.h"

static void init_serv_command_array(serv_command_t *(*commands[])(void))
{
    commands[0] = get_connect_nbr_command;
    commands[1] = get_inventory_command;
    commands[2] = get_take_command;
    commands[3] = get_forward_command;
    commands[4] = get_right_command;
    commands[5] = get_look_command;
    commands[6] = get_fork_command;
    commands[7] = get_eject_command;
    commands[8] = get_set_command;
    commands[9] = get_incantation_command;
    commands[10] = get_left_command;
    commands[11] = get_broadcast_command;
}

static void init_serv_command_names(const char *command_names[])
{
    command_names[0] = "Connect_nbr";
    command_names[1] = "Inventory";
    command_names[2] = "Take";
    command_names[3] = "Forward";
    command_names[4] = "Right";
    command_names[5] = "Look";
    command_names[6] = "Fork";
    command_names[7] = "Eject";
    command_names[8] = "Set";
    command_names[9] = "Incantation";
    command_names[10] = "Left";
    command_names[11] = "Broadcast";
}

serv_command_t *select_serv_command(const char *command)
{
    static serv_command_t *(*serv_commands[12])(void) = {NULL};
    static const char *serv_command_names[12] = {NULL};

    if (command == NULL || command[0] == '\0') {
        log_server_err("Command is NULL or empty\n");
        return NULL;
    }
    if (serv_commands[0] == NULL)
        init_serv_command_array(serv_commands);
    if (serv_command_names[0] == NULL)
        init_serv_command_names(serv_command_names);
    for (size_t i = 0; i < 12 && serv_commands[i] &&
        serv_command_names[i]; i++) {
        if (safe_strcmp(command, serv_command_names[i]) == 0) {
            return serv_commands[i]();
        }
    }
    log_server_err("Unknown command: %s\n", command);
    return NULL;
}
