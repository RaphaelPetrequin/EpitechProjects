/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** error
*/

#ifndef ERROR_H
    #define ERROR_H

    #include <stdbool.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <errno.h>

void usage(void);
bool error_detected(int nb_elems, char **elems);

#endif /* ERROR_H */
