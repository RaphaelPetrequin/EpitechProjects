#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "brain.h"

/**
 * @brief Entry point for the Gomoku brain executable.
 *
 * Seeds the random generator, initializes the brain, processes incoming
 * commands until END is received, and performs cleanup before exiting.
 *
 * @return EXIT_SUCCESS when the program terminates normally.
 */
int main(void)
{
    srand((unsigned int)time(NULL));
    brain_t brain;

    brain_init(&brain);

    char buffer[INPUT_BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), stdin))
    {
        if (!brain_handle_command(&brain, buffer, stdin))
        {
            break;
        }
    }

    brain_cleanup(&brain);

    return 0;
}
