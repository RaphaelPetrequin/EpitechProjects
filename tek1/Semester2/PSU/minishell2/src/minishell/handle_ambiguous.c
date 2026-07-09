/*
** EPITECH PROJECT, 2024
** B-PSU-200-STG-2-1-minishell2-raphael.petrequin
** File description:
** handle_ambiguous
*/

#include "minishell2.h"

void incr_cpt(int *cpt, char *input, char separator)
{
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == '|')
            (*cpt) = 0;
        if ((input[i] == separator && input[i + 1] != separator)
        || (input[i] == separator && input[i + 1] == separator))
            (*cpt)++;
        if (input[i] == separator && input[i + 1] == separator)
            i++;
    }
}

int handle_ambiguous_output(char *input)
{
    int cpt = 0;
    int i = 0;

    for (; input[i] != '\0'; i++);
    if (input[i - 1] == '>') {
        mini_printf("Missing name for redirect.\n");
        return ITSFAIL;
    }
    incr_cpt(&cpt, input, '>');
    if (cpt > 1) {
        mini_printf("Ambiguous output redirect.\n");
        return ITSFAIL;
    }
    return ITSSUCCESS;
}

int handle_ambiguous_input(char *input)
{
    int cpt = 0;
    int i = 0;

    for (; input[i] != '\0'; i++);
    if (input[i - 1] == '<') {
        mini_printf("Missing name for redirect.\n");
        return ITSFAIL;
    }
    incr_cpt(&cpt, input, '<');
    if (cpt > 1) {
        mini_printf("Ambiguous input redirect.\n");
        return ITSFAIL;
    }
    return ITSSUCCESS;
}
