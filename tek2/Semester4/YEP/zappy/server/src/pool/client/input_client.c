/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** client
*/

#include "server.h"
#include "client.h"
#include "my.h"

#include <stdbool.h>
#include <fcntl.h>
#include <errno.h>

/*@brief
* Read the data sent by a client.
* It reads data from the file descriptor, tokenizes it by newline,
* and stores the commands in the client's command queue.
*/
static ssize_t read_client_data(int fd, char *buffer, size_t buffer_size,
    client_t *client)
{
    ssize_t len = read(fd, buffer, buffer_size - 1);
    char *command = NULL;

    if (len <= 0)
        return len;
    buffer[len] = '\0';
    command = strtok(buffer, "\n");
    while (command) {
        replace_first_null(client->cmd, command, MAX_COMMANDS);
        command = strtok(NULL, "\n");
    }
    return len;
}

/*@brief
* Read the data from a client and store the input in the client's commands.
* If the read operation fails or the client disconnects, it removes the client.
*/
void handle_client_input(server_t *server, int i)
{
    int fd = server->poll_fds[i].fd;
    client_t *client = find_client_by_fd(server->clients, fd);
    char buffer[BUFFER_SIZE];
    ssize_t len = 0;

    if (!client)
        return;
    len = read_client_data(fd, buffer, BUFFER_SIZE, client);
    if (len == 0) {
        log_server("Client %d disconnected (EOF)\n", fd);
        remove_client(server, i);
        return;
    }
    if (len < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
            return;
        remove_client(server, i);
        return;
    }
    exec_client_command(server, client, fd);
}

client_t *find_client_by_fd(client_t *clients, int fd)
{
    while (clients) {
        if (clients->fd == fd)
            return clients;
        clients = clients->next;
    }
    return NULL;
}
