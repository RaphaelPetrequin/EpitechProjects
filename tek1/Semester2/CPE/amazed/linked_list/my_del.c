/*
** EPITECH PROJECT, 2023
** organized
** File description:
** delete function
*/

#include "../include/my.h"

int comparator(int const id, int const ref)
{
    if (id == ref)
        return (0);
    else
        return (1);
}

void del_loop_content(link_t *tmp, link_t *prev, link_t **begin)
{
    if (prev == NULL)
        *begin = tmp->next;
    else
        prev->next = tmp->next;
    tmp = tmp->next;
}

int delete_in_list(link_t **begin, char const *ref, int (*comp)())
{
    link_t *tmp = *begin;
    link_t *prev = NULL;
    int check = 0;

    while (tmp != NULL) {
        if (comp(tmp->node->name, ref) == 0) {
            del_loop_content(tmp, prev, begin);
            check += 1;
        }
        prev = tmp;
        tmp = tmp->next;
    }
    return check;
}
