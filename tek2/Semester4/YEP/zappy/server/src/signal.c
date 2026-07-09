/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** signal
*/

#include "server.h"
#include <signal.h>

/**
 * @brief Is called for every Ctrl + C
 * @param int th enumber of the signal
 * @return Nothing
 */
void signal_handler(int signum)
{
    if (signum == SIGINT) {
        printf("\nCtrl + C pressed, cleaning up...\n");
        printf("Server shutting down...\n");
        exit(0);
    }
}

/**
 * @brief Is called at the end of the program
 * @return Nothing
 */
void atexit_handler(void)
{
    server_t *server = get_server_instance();

    if (server) {
        free_server(server);
    }
}
