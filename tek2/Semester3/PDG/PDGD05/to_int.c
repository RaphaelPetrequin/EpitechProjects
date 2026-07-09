/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** to_int.c
*/

#include "string.h"

int to_int(const string_t *this)
{
    if (this && this->str)
        return atoi(this->str);
    return 0;
}
