/*
** EPITECH PROJECT, 2023
** organized
** File description:
** add function
*/

#include "../include/my.h"

void add_node(input_t **list, char *data)
{
    input_t *new = malloc(sizeof(input_t));
    input_t *tmp = *list;

    if (new == NULL)
        return;
    new->line = my_strdup(data);
    new->next = NULL;
    if (!tmp) {
        *list = new;
        return;
    }
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = new;
}

node_t *init_node(char *name, int posx, int posy)
{
    node_t *new = malloc(sizeof(node_t));

    new->name = my_strdup(name);
    new->posx = posx;
    new->posy = posy;
    new->occupied = 0;
    new->id_robot = 0;
    new->weight = -1;
    new->connect = NULL;
    return new;
}

void add_node_to_link(link_t **list, node_t *node)
{
    link_t *new = malloc(sizeof(link_t));
    link_t *tmp = *list;

    if (new == NULL)
        return;
    new->node = node;
    new->next = NULL;
    if (!tmp) {
        new->prev = NULL;
        *list = new;
        return;
    }
    while (tmp->next)
        tmp = tmp->next;
    new->prev = tmp;
    tmp->next = new;
}
