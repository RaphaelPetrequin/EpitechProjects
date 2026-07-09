/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** clear.c
*/

#include "string.h"

void clear(string_t *this)
{
    if (this && this->str) {
        free(this->str);
        this->str = strdup("");
    }
}
