/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-amazed-luca1.vancomerbeke
** File description:
** error_handling
*/

#include "../include/my.h"

static int start_fun(char *str, trash_t *poubelle)
{
    if (my_strcmp(str, "##start") == 0)
        poubelle->start += 1;
}

static int end_fun(char *str, trash_t *poubelle)
{
    if (my_strcmp(str, "##end") == 0)
        poubelle->end += 1;
}

static int link_fun(char **tab, trash_t *poubelle, int i)
{
    if (poubelle->cmp == 1 && tab[i][0] != '#' && i != 0 && tab[i][0] != 'P') {
        poubelle->link++;
    }
}

static int no_start_end(trash_t *poubelle)
{
    if (poubelle->start == 0 || poubelle->end == 0)
        return 84;
    if (poubelle->link == 0)
        return 84;
    return 0;
}

void print_array(char **array)
{
    for (int k = 0; array[k] != NULL; k++) {
        if (array[k][0] == '#' && array[k][1] != '#')
            break;
        if (array[k][0] != '#' || (my_strcmp(array[k], "##start") == 0 ||
        my_strcmp(array[k], "##end") == 0))
            my_putstr(array[k]);
        if (array[k + 1] != NULL)
            my_putchar(' ');
    }
    my_putchar('\n');
}

void print_good_diez(int i, char **tab, trash_t *poubelle)
{
    if (i == 0)
        my_putstr("#number_of_robots\n");
    if (((i != 0 && poubelle->cmp > 1 && tab[i][0] != 'P') ||
    my_strcmp(tab[i], "##start") == 0) && poubelle->number == 0) {
        my_putstr("#rooms\n");
        poubelle->number = 1;
    }
    if (poubelle->cmp == 1 && tab[i][0] != '#' && i != 0 && tab[i][0] != 'P'
    && poubelle->tunnels == 0) {
        my_putstr("#tunnels\n");
        poubelle->tunnels = 1;
    }
    if (tab[i][0] == 'P' && poubelle->moves == 0) {
        my_putstr("#moves\n");
        poubelle->moves = 1;
    }
}

int error_handling_two(char **tab, char **array,
    trash_t *poubelle, context_t *ctxt)
{
    for (int i = 0; tab[i] != NULL; i++) {
        array = my_str_to_word_array_condition(tab[i], " \n");
        for (poubelle->cmp = 0; array[poubelle->cmp] != NULL; poubelle->cmp++);
        if (i == 0 && (poubelle->cmp != 1 || (my_strcmp(tab[i], "##start")
        == 0 || my_strcmp(tab[i], "##end") == 0)))
            return 84;
        start_fun(tab[i], poubelle);
        end_fun(tab[i], poubelle);
        if (poubelle->end > 1 || poubelle->start > 1)
            return 84;
        if (handling_links(poubelle->cmp, i, tab, ctxt) == 84 ||
        handling_number(i, poubelle->cmp, tab, array) == 84)
            return 84;
        link_fun(tab, poubelle, i);
        print_good_diez(i, tab, poubelle);
        print_array(array);
    }
    return no_start_end(poubelle);
}
