/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** empty.c
*/

#include "string.h"

int empty(const string_t *this)
{
    if (this && this->str)
        return this->str[0] == '\0';
    return 1;
}
