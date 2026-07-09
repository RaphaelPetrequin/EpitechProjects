/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** process_client
*/

#include "client.h"
#include "gui_command.h"
#include "server_command.h"
#include "my.h"
#include <stdbool.h>

/*@brief
* Executes a GUI command received from a client with no delay
* @param server The server instance.
* @param client The client instance.
* @param fd The file descriptor of the client.
*/
static void execute_gui_command(server_t *server, client_t *client,
    const char *command)
{
    char **command_content = my_str_to_word_array(command, ' ');
    gui_command_t *cmd = select_gui_command(command_content[0]);

    if (cmd == NULL) {
        send_message(client, UNKNOWN_COMMAND);
        log_server("Gui %d sent unknown command: '%s'\n", client->fd, command);
        my_free_tab(command_content, -1);
        return;
    }
    if (cmd->params_check(cmd, client, command_content)) {
        cmd->run(server, client, command_content);
    } else {
        send_message(client, INVALID_PARAM);
        log_server("Gui %d sent invalid parameters for command: '%s'\n",
            client->fd, command);
    }
    my_free_tab(command_content, -1);
}

/*@brief
* Process teh first command if the client is not authenticated
* or if the client is a GUI client.
* This is due to the fact that client will not wait, where ia need a delay
*/
static bool process_first_client_command(server_t *server, client_t *client,
    int fd, const char *command)
{
    if (!client->authenticated) {
        authenticate_client(server, client, fd, command);
        return true;
    } else if (client->is_gui) {
        execute_gui_command(server, client, command);
        return true;
    }
    return false;
}

/*@brief
* Handles the commands received from a client.
* Processes the first command in the client's command queue,
* removes it from the queue, and shifts remaining commands.
*
* @param server The server instance.
* @param client The client instance.
* @param fd The file descriptor of the client.
*/
void exec_client_command(server_t *server, client_t *client, int fd)
{
    bool executed = false;

    if (client->cmd[0] == NULL)
        return;
    executed = process_first_client_command(server, client,
        fd, client->cmd[0]);
    if (executed == true)
        remove_used_command(client);
}
