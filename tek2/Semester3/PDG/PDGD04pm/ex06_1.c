/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04pm-raphael.petrequin
** File description:
** ex06_1.c
*/

#include "list.h"
#include "queue.h"

void *queue_front(queue_t *queue)
{
    return list_get_elem_at_front(queue);
}
