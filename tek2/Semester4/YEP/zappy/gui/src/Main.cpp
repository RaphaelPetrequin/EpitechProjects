/*
** EPITECH PROJECT, 2025
** DEFINE_NAME
** File description:
** main
*/

#include "Mediator.hpp"
#include <iostream>
#include <cstring>

#define HOST "localhost"
#define PORT 5000

void print_usage(const char* prog)
{
    std::cout << "USAGE: " << prog << " -p port -h machine\n"
              << "option description\n"
              << "  -p port     port number\n"
              << "  -h machine  hostname of the server\n";
}

/**
 * @brief The main function that initializes the Mediator and starts the GUI.
 */
int main(int argc, char **argv)
{
    const char* host; int port;

    for (int i = 1; i < argc; ++i)
    {
        if (strcmp(argv[i], "-p") == 0 && i + 1 < argc)
        {
            port = std::atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-h") == 0 && i + 1 < argc)
        {
            host = argv[++i];
        }
        else if (strcmp(argv[i], "-help") == 0 || strcmp(argv[i], "--help") == 0)
        {
            print_usage(argv[0]);
            return 0;
        }
    }

    Mediator gui(host, port);
    return gui.run();
}
