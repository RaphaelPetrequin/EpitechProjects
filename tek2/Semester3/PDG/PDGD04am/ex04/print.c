/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** print.c
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "print.h"

void print_normal(const char *str)
{
    printf("%s\n", str);
}

void print_reverse(const char *str)
{
    for (int i = (strlen(str) - 1); i >= 0; i--)
        printf("%c", str[i]);
    printf("\n");
}

void print_upper(const char *str)
{
    for (int i = 0; i < strlen(str); i++)
        printf("%c", toupper(str[i]));
    printf("\n");
}

void print_42(const char *str)
{
    printf("42\n");
}

void do_action(action_t action, const char *str)
{
    void (*fcts_action[PRINT_COUNT])(const char *) = {
        print_normal,
        print_reverse,
        print_upper,
        print_42
    };

    if (action >= 0
    && action < (sizeof(fcts_action) / sizeof((fcts_action)[0])))
        fcts_action[action](str);
}
