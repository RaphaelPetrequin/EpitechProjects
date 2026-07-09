/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Exercice 06
*/

#include "test.h"

/*
 * because str() macro allocates
 */
void print_clear(Object *var)
{
    char *string = str(var);

    printf("%s\n", string);
    free(string);
}

/*
 * destroy several Object
 */
void destroy(unsigned int count, ...)
{
    Object *var = NULL;
    va_list args;

    va_start(args, count);
    for (unsigned int i = 0; i < count; i++) {
        var = va_arg(args, Object *);
        if (var) {
            delete(var);
        }
    }
    va_end(args);
}
