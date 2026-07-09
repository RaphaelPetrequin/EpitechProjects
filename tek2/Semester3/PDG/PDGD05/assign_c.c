/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** assign_c.c
*/

#include "string.h"

void assign_c(string_t *this, const char *s)
{
    if (this) {
        if (this->str)
            free(this->str);
        this->str = s ? strdup(s) : NULL;
    }
}
