/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** concat.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "concat.h"

void concat_strings(const char *str1, const char *str2, char **res)
{
    int res_len = strlen(str1) + strlen(str2);

    *res = malloc(sizeof(char *) * (res_len + 1));
    *res[0] = '\0';
    strcat(*res, str1);
    strcat(*res, str2);
}

void concat_struct(concat_t *str)
{
    int res_len = strlen(str->str1) + strlen(str->str2);

    str->res = malloc(sizeof(char *) * (res_len + 1));
    str->res[0] = '\0';
    strcat(str->res, str->str1);
    strcat(str->res, str->str2);
}
