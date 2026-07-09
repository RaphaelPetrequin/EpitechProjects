/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** client
*/

#include "server.h"
#include "client.h"
#include "gui_command.h"
#include "my.h"

static void notify_death(server_t *server, client_t *client)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "pdi #%d\n", client->player->id);
    send_to_all_gui(server, buffer);
    log_server("Player %d died due to disconnection\n",
        client->fd);
}

static void free_client(client_t *client, server_t *server)
{
    if (!client)
        return;
    my_free_tab_content(client->cmd, -1);
    if (client->is_gui == false && client->player->alive)
        notify_death(server, client);
    if (client->log_fd >= 0)
        close(client->log_fd);
    free(client);
}

void remove_client(server_t *server, int i)
{
    int fd = server->poll_fds[i].fd;
    client_t **prev = &server->clients;
    client_t *to_free;

    if (fd >= 0)
        close(fd);
    for (size_t j = (size_t)i; j < server->nb_fds - 1; ++j)
        server->poll_fds[j] = server->poll_fds[j + 1];
    server->nb_fds--;
    memset(&server->poll_fds[server->nb_fds], 0, sizeof(struct pollfd));
    while (*prev) {
        if ((*prev)->fd == fd) {
            to_free = *prev;
            *prev = to_free->next;
            free_client(to_free, server);
            break;
        }
        prev = &(*prev)->next;
    }
    log_server("Client %d disconnected\n", fd);
}
