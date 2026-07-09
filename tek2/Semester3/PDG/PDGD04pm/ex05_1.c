/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex05_1.c
*/

#include "list.h"
#include "stack.h"

void *stack_top(stack_t *stack)
{
    return list_get_elem_at_front(stack);
}
