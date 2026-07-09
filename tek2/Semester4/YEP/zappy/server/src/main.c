/*
** EPITECH PROJECT, 2025
** Scripts
** File description:
** main
*/

#include "server.h"
#include "my.h"
#include "argument_parser.h"

#include <signal.h>

/**
* @brief Sets up the server instance and parses command-line arguments.
* This function initializes the server instance, parses command-line arguments,
* fills the map, and spawns resources randomly.
* @param ac The argument count.
* @param av The argument vector.
* @param server Pointer to a pointer to the server instance.
* @return 0 on success, 84 on failure.
*/
static int setup_server(int ac, char **av, server_t **server)
{
    *server = get_server_instance();
    if (parse_arguments(ac, av, *server) != 0) {
        display_help();
        exit(84);
    }
    fill_map((*server)->game->map, (*server)->game->map->width,
        (*server)->game->map->height);
    random_spawn((*server)->game->map);
    random_eggs_spawn(*server);
    return 0;
}

/**
 * @brief Sets up signal handlers for the server.
 * This function sets up a handler for SIGINT (Ctrl + C)*
 * It also registers an atexit handler
 * Both handlers are used to clean up resources before the server exits.
 * @return 0 on success, 84 on failure.
 */
static int setup_handlers(void)
{
    if (signal(SIGINT, signal_handler) == SIG_ERR) {
        fprintf(stderr, "Error setting up signal handler.\n");
        return 84;
    }
    atexit(atexit_handler);
    return 0;
}

/**
 * @brief Prints the server's configuration data.
 * This function prints the server's IP addresses, port, map size,
 * number of clients, and team names to the standard output.
 * @param server The server instance containing the configuration data.
 */
static void print_data(server_t *server)
{
    char command[1024];

    printf("Server started on the following ips:\n");
    snprintf(command, sizeof(command), "%s|%s|%s", IP_CMD, GREP_CMD, CUT_CMD);
    system(command);
    printf("Port: %zu\n\n", server->port);
    printf("Map size: %zu x %zu\n", server->game->map->width,
        server->game->map->height);
    printf("Number of clients: %zu\n", server->clients_nb);
    printf("Team names: ");
    for (int i = 0; server->game->teams && server->game->teams[i] &&
        server->game->teams[i]->name; i++)
        printf("%s ", server->game->teams[i]->name);
    printf("\n");
}

int main(int ac, char **av)
{
    server_t *server = NULL;

    if (system("mkdir -p logs/server/gui") != 0 ||
        system("mkdir -p logs/server/player") != 0) {
        fprintf(stderr, "Error creating logs directory.\n");
        return 84;
    }
    if (setup_handlers() == 84 || setup_server(ac, av, &server) != 0)
        return 84;
    print_data(server);
    if (setup_server_socket(server) != 0) {
        fprintf(stderr, "Erreur lors de la configuration du socket.\n");
        exit(84);
    }
    if (run_server(server) != 0) {
        fprintf(stderr, "Erreur lors du lancement du serveur.\n");
        exit(84);
    }
    exit(0);
}
