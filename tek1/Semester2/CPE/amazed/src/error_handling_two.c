/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-amazed-luca1.vancomerbeke
** File description:
** error_handling_two
*/

#include "../include/my.h"

static void init_poubelle(trash_t *poubelle)
{
    poubelle->cmp = 0;
    poubelle->end = 0;
    poubelle->link = 0;
    poubelle->start = 0;
    poubelle->tunnels = 0;
    poubelle->moves = 0;
    poubelle->number = 0;
}

char **get_tab(char **tab, context_t *ctxt)
{
    input_t *tmp_scd = ctxt->input;
    input_t *head = tmp_scd;

    tab = malloc(sizeof(char *) * (size_tab(head, tmp_scd) + 1));
    tab = fill_tab(tab, tmp_scd);
    return tab;
}

int error_handling(context_t *ctxt)
{
    char **tab;
    char **array;
    trash_t *poubelle = malloc(sizeof(trash_t));

    init_poubelle(poubelle);
    tab = get_tab(tab, ctxt);
    return error_handling_two(tab, array, poubelle, ctxt);
}
