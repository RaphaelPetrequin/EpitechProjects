/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** error
*/

#include "error.h"

void usage(void)
{
    fprintf(stderr,
    "USAGE: ./panoramix <nb_villagers> <pot_size> <nb_fights> <nb_refills>\n"
    );
}

static bool error_in_elems(char *elem)
{
    char *endptr = NULL;
    long value;

    if (elem == NULL || *elem == '\0')
        return true;
    value = strtol(elem, &endptr, 10);
    if (*endptr != '\0')
        return true;
    if (value <= 0) {
        usage();
        fprintf(stderr, "Values must be >0.\n");
        return true;
    }
    if (errno == ERANGE)
        return true;
    return false;
}

bool error_detected(int nb_elems, char **elems)
{
    if (nb_elems != 5) {
        usage();
        return true;
    }
    for (int index = 1; index < nb_elems; index++) {
        if (error_in_elems(elems[index]))
            return true;
    }
    return false;
}
