/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** compare_c.c
*/

#include "string.h"

int compare_c(const string_t *this, const char *str)
{
    return strcmp(this->str ? this->str : "", str);
}
