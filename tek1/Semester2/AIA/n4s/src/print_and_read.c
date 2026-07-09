/*
** EPITECH PROJECT, 2023
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** print_and_read.c
*/

#include "my.h"

int print_and_read(char *str, char **buf)
{
    size_t len = 0;

    if (!str)
        return 84;
    write(1, str, strlen(str));
    fflush(stdout);
    if (getline(buf, &len, stdin) == -1)
        return 84;
    return 0;
}

void putfloat(float num)
{
    char buffer[20];

    sprintf(buffer, "%.2f", num);
    write(1, buffer, strlen(buffer));
}

int print_and_read_value(char *str, float value, char **buf)
{
    size_t len = 0;

    if (!str)
        return 84;
    write(1, str, strlen(str));
    putfloat(value);
    write(1, "\n", 1);
    fflush(stdout);
    if (getline(buf, &len, stdin) == -1)
        return 84;
    return 0;
}
