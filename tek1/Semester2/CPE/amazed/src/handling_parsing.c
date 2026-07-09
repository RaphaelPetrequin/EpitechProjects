/*
** EPITECH PROJECT, 2024
** lala
** File description:
** handling_parsing
*/

#include "../include/my.h"

int get_index(link_t *tmp, char *str, int index)
{
    if (my_strcmp(str, tmp->node->name) == 0)
        index += 1;
    return index;
}

int handling_links_two(char **tab_two, int index, context_t *ctxt)
{
    link_t *tmp = NULL;

    for (int j = 0; tab_two[j] != NULL; j++) {
        tmp = ctxt->links;
        index = 0;
        while (tmp != NULL) {
            index = get_index(tmp, tab_two[j], index);
            tmp = tmp->next;
        }
        if (index == 0)
            return 84;
    }
    return 0;
}

int handling_links(int cmp, int i, char **tab, context_t *ctxt)
{
    int index = 0;
    char **tab_two;
    link_t *tmp;

    if (cmp == 1 && tab[i][0] != '#' && i != 0 && tab[i][0] != 'P') {
        tab_two = my_str_to_word_array_condition(tab[i], "-\n");
        for (cmp = 0; tab_two[cmp] != NULL; cmp++);
        if (cmp != 2)
            return 84;
        if (handling_links_two(tab_two, index, ctxt) == 84)
            return 84;
    }
    return 0;
}

int handling_number_two(char **array)
{
    for (int j = 0; array[j] != NULL; j++) {
        if (array[0][0] != '#' && (array[j][0] > 57 || array[j][0] < 48))
            continue;
        if (array[j][0] == '#')
            break;
        if (my_getnbr(array[j]) == 0 && my_strlen(array[j]) > 1)
            return 84;
        if (array[j][0] > 57 || array[j][0] < 48)
            return 84;
    }
    return 0;
}

int handling_number(int i, int cmp, char **tab, char **array)
{
    if (i != 0 && tab[i][0] != '#' && cmp > 1 && tab[i][0] != 'P') {
        return handling_number_two(array);
    }
    return 0;
}
