/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** sender
*/

#ifndef SENDER_H
    #define SENDER_H

typedef struct server_s server_t;
typedef struct client_s client_t;

void send_to_all_gui(server_t *server, const char *message);
void send_message(client_t *client, const char *message);
void log_server(const char *message, ...);
void log_server_err(const char *message, ...);

#endif // SENDER_H
