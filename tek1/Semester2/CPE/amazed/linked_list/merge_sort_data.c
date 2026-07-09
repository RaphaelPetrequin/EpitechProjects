/*
** EPITECH PROJECT, 2023
** organized
** File description:
** merge sort data
*/

#include "my.h"

int mergesort_data_asc_list(list_t **list)
{
    list_t *begin = *list;
    list_t *half_a = NULL;
    list_t *half_b = NULL;

    if ((begin == NULL) || (begin->next == NULL))
        return 0;
    frontbacksplit(begin, &half_a, &half_b);
    mergesort_data_asc_list(&half_a);
    mergesort_data_asc_list(&half_b);
    *list = merge_sorted_data_asc_lists(half_a, half_b);
    return 0;
}

list_t *merge_sorted_data_asc_lists(list_t *node_a, list_t *node_b)
{
    list_t *res = NULL;

    if (node_a == NULL)
        return (node_b);
    else if (node_b == NULL)
        return (node_a);
    if (string_comparator(node_a->data, node_b->data) == 1) {
        res = node_a;
        res->next = merge_sorted_data_asc_lists(node_a->next, node_b);
    } else {
        res = node_b;
        res->next = merge_sorted_data_asc_lists(node_a, node_b->next);
    }
    return (res);
}

void frontbacksplit(list_t *src, list_t **frontRef, list_t **backRef)
{
    list_t *slow = src;
    list_t *fast = src->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *frontRef = src;
    *backRef = slow->next;
    slow->next = NULL;
}
