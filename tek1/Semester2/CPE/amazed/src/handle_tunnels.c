/*
** EPITECH PROJECT, 2024
** B-CPE-S2
** File description:
** handle_tunnels
*/

#include "../include/my.h"

int find_node(link_t **link, char *name)
{
    bool found = false;

    while ((*link)) {
        if (my_strcmp((*link)->node->name, name) == 0)
            return 0;
        (*link) = (*link)->next;
    }
    return 84;
}

int connect_nodes(link_t **links, char *n1, char *n2)
{
    link_t *tmp = *links;
    link_t *connect_to = *links;

    if (find_node(&tmp, n1) == 84)
        return 84;
    if (find_node(&connect_to, n2) == 84)
        return 84;
    add_node_to_link(&tmp->node->connect, connect_to->node);
    add_node_to_link(&connect_to->node->connect, tmp->node);
    return 0;
}

int is_a_tunnel(char *str)
{
    char **arr = NULL;
    int count = 0;

    if (str == NULL)
        return -1;
    arr = my_str_to_word_array_condition(str, " ");
    for (; arr[count]; count++);
    if (count != 1)
        return 0;
    arr = my_str_to_array(str, '-');
    for (count = 0; arr[count]; count++);
    if (count != 2)
        return 0;
    else
        return 1;
}

int handle_tunnels(context_t *ctxt)
{
    link_t *tmp = ctxt->links;
    input_t *input = ctxt->input;
    char **arr = NULL;

    for (; input; input = input->next) {
        if (!is_a_tunnel(input->line))
            continue;
        arr = my_str_to_array(input->line, '-');
        if (connect_nodes(&ctxt->links, arr[0], arr[1]) == 84)
            return 84;
    }
    return 0;
}
