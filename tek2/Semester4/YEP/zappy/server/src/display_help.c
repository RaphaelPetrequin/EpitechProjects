/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** display_help
*/

#include "server.h"

void display_help(void)
{
    FILE *help_file = fopen("server/content/help.txt", "r");
    char buffer[1024];

    if (!help_file) {
        perror("Error opening help file");
        return;
    }
    while (fgets(buffer, sizeof(buffer), help_file)) {
        printf("%s", buffer);
    }
    fclose(help_file);
}
