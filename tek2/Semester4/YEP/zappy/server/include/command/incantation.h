/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** incantation
*/

#ifndef INCANTATION_H
    #define INCANTATION_H

    #include "server_command.h"
    #include "gui_command.h"
    #include "server.h"
    #include "client.h"

    #include <stdbool.h>

bool evolve_if_possible(server_t *server, client_t *client);
bool check_requirements(server_t *server, client_t *client);
void start_incantation(server_t *server, client_t *client);

#endif
