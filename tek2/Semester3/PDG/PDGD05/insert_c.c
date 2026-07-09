/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** insert_c.c
*/

#include "string.h"

void insert_c(string_t *this, size_t pos, const char *str)
{
    size_t current_len;
    size_t str_len;
    char *new_str;

    if (this && str) {
        current_len = strlen(this->str);
        str_len = strlen(str);
        if (pos > current_len)
            pos = current_len;
        new_str = malloc(current_len + str_len + 1);
        if (!new_str)
            return;
        strncpy(new_str, this->str, pos);
        strcpy(new_str + pos, str);
        strcpy(new_str + pos + str_len, this->str + pos);
        free(this->str);
        this->str = new_str;
    }
}
