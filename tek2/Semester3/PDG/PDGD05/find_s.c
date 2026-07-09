/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** find_s.c
*/

#include "string.h"

int find_s(const string_t *this, const string_t *str, size_t pos)
{
    const char *found;

    if (this && str && pos <= strlen(this->str)) {
        found = strstr(this->str + pos, str->str);
        if (found)
            return found - this->str;
    }
    return -1;
}
