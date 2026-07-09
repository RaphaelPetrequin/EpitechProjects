/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** find_c.c
*/

#include "string.h"

int find_c(const string_t *this, const char *str, size_t pos)
{
    const char *found;

    if (this && str && pos <= strlen(this->str)) {
        found = strstr(this->str + pos, str);
        if (found)
            return found - this->str;
    }
    return -1;
}
