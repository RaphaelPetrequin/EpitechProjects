/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** server.c
*/

#include "server.h"
#include "my.h"

/*@brief
* @brief Retrieves the singleton instance of the server.
* This function initializes the server instance if it has not been created yet.
* It ensures that only one instance of the server exists.
* @return A pointer to the server instance, or NULL if initialization fails.
*/
server_t *get_server_instance(void)
{
    static server_t *server_instance = NULL;
    static bool initialized = false;

    if (server_instance == NULL && !initialized) {
        initialized = true;
        server_instance = my_malloc(sizeof(server_t));
        init_server(server_instance);
    }
    return server_instance;
}
