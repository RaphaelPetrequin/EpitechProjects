/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** at.c
*/

#include "string.h"

char string_at(const string_t *this, size_t pos)
{
    if (this && this->str && pos < strlen(this->str))
        return this->str[pos];
    return -1;
}
