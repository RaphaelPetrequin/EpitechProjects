/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** compare_s.c
*/

#include "string.h"

int compare_s(const string_t *this, const string_t *str)
{
    return strcmp(this->str ? this->str : "", str->str ? str->str : "");
}
