/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** string_destroy.c
*/

#include "string.h"

void string_destroy(string_t *this)
{
    if (this && this->str) {
        free(this->str);
        this->str = NULL;
    }
}
