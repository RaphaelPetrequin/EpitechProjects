/*
** EPITECH PROJECT, 2024
** B-CPE-S2
** File description:
** algo
*/

#include "../include/my.h"

link_t *find_the_node(link_t **links, char *ref)
{
    link_t *tmp = *links;

    for (; tmp; tmp = tmp->next)
        if (my_strcmp(tmp->node->name, ref) == 0)
            return tmp;
    return NULL;
}

static void free_ll(path_t *list)
{
    path_t *tmp = NULL;
    link_t *ltmp = NULL;

    if (!list)
        return;
    while (list) {
        tmp = list->next;
        while (list->way) {
            ltmp = list->way->next;
            free(list->way);
            list->way = ltmp;
        }
        free(list);
        list = tmp;
    }
    return;
}

static int hold_cases(path_t **list, path_t *tmp, path_t *new)
{
    if (!tmp) {
        *list = new;
        return 84;
    }
    if (new->weight > (*list)->weight && (*list)->weight != -1) {
        free(new);
        return 84;
    } else if (new->weight < (*list)->weight || (*list)->weight == -1) {
        free_ll(*list);
        *list = new;
        return 84;
    }
    return 0;
}

void add_node_to_path(path_t **list, link_t *data, int w)
{
    path_t *new = malloc(sizeof(path_t));
    path_t *tmp = *list;

    if (new == NULL)
        return;
    new->way = data;
    new->weight = w;
    new->next = NULL;
    if (hold_cases(list, tmp, new) != 0)
        return;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = new;
}

link_t *get_smallest_node(link_t *ref, context_t *ctxt)
{
    link_t *connect = ref->node->connect;

    for (; connect; connect = connect->next) {
        if (connect->node->weight == ref->node->weight - 1)
            return connect;
    }
}

void get_this_path(context_t *ctxt, link_t *ref)
{
    link_t *tmp = ref;
    link_t *list = NULL;

    add_node_to_link(&list, ref->node);
    while (tmp && my_strcmp(tmp->node->name, ctxt->start) != 0) {
        tmp = get_smallest_node(tmp, ctxt);
        add_node_to_link(&list, tmp->node);
    }
    if (my_strcmp(tmp->node->name, ctxt->start) == 0) {
        add_node_to_path(&ctxt->paths, list, ref->node->weight);
    }
}

static int find_smallest_path(context_t *ctxt, link_t *ref, link_t *start,
    int w)
{
    link_t *tmp = NULL;

    if (!ref->node || !ref->node->connect)
        return 0;
    if (ref->node->weight == -1 || ref->node->weight > w)
        ref->node->weight = w;
    if (my_strcmp(ref->node->name, ctxt->end) == 0) {
        get_this_path(ctxt, ref);
        return 1;
    }
    tmp = ref->node->connect;
    while (tmp && ref->node->weight == w) {
        find_smallest_path(ctxt, tmp, start, w + 1);
        tmp = tmp->next;
    }
    return 0;
}

int pathfinding(context_t *ctxt)
{
    int w = 0;
    link_t *start = find_the_node(&ctxt->links, ctxt->start);

    if (!start->node->connect)
        return 84;
    find_smallest_path(ctxt, start, start, w);
    return 0;
}
