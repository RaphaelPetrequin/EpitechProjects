/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** assign_s.c
*/

#include "string.h"

void assign_s(string_t *this, const string_t *str)
{
    if (this && str) {
        if (this->str)
            free(this->str);
        this->str = str->str ? strdup(str->str) : NULL;
    }
}
