/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** safe_atoi
*/

#include "my.h"
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>

bool safe_atoi(const char *str, int *out)
{
    char *endptr = NULL;
    long value;

    if (str == NULL || *str == '\0')
        return false;
    errno = 0;
    value = strtol(str, &endptr, 10);
    if (errno != 0 || *endptr != '\0' || value > INT_MAX || value < INT_MIN)
        return false;
    *out = (int)value;
    return true;
}
