/*
** EPITECH PROJECT, 2024
** B-CPE-S2
** File description:
** parser
*/

#include "../include/my.h"

int half_give_function(char **array, char **tab_scd, context_t *ctxt)
{
    int itmp1 = 0;
    int itmp2 = 0;
    node_t *node_tmp = NULL;

    for (int i = 0; array[i]; i++) {
        tab_scd = my_str_to_word_array_condition(array[i], " ");
        if (!tab_scd[0] || !tab_scd[1] || !tab_scd[2])
            return 84;
        itmp1 = my_getnbr(tab_scd[1]);
        itmp2 = my_getnbr(tab_scd[2]);
        if (itmp1 < 0 || itmp2 < 0)
            return 84;
        node_tmp = init_node(tab_scd[0], itmp1, itmp2);
        add_node_to_link(&ctxt->links, node_tmp);
    }
    return 0;
}

int give_linked_list(context_t *ctxt)
{
    link_t *tmp_link = ctxt->links;
    link_t *head_two = tmp_link;
    input_t *tmp_scd = ctxt->input;
    input_t *head = tmp_scd;
    char **tab;
    char **tab_scd;
    char **array;
    int i = 0;

    tab = malloc(sizeof(char *) * (size_tab(head, tmp_scd) + 1));
    tab = fill_tab(tab, tmp_scd);
    array = malloc(sizeof(char *) * (name_position(tab) + 1));
    array = fill_array(tab, array);
    if (half_give_function(array, tab_scd, ctxt) == 84)
        return 84;
    return 0;
}

int give_the_error(context_t *ctxt, int nb_start, int nb_end)
{
    if (give_linked_list(ctxt) == 84)
        return 84;
    if (handle_tunnels(ctxt) == 84)
        return 84;
    if (nb_end == 0 || nb_start == 0)
        return 84;
    return 0;
}

int parse_file(context_t *ctxt)
{
    input_t *tmp = ctxt->input;
    int nb_start = 0;
    int nb_end = 0;
    int cpt = 0;

    if (handle_nb_robots(tmp, ctxt, &cpt) != 0)
        return 84;
    for (; cpt > 0; cpt--)
        tmp = tmp->next;
    tmp = tmp->next;
    while (tmp != NULL) {
        if (handle_start(tmp, ctxt, &nb_start) != 0)
            return 84;
        if (handle_end(tmp, ctxt, &nb_end) != 0)
            return 84;
        tmp = tmp->next;
    }
    return give_the_error(ctxt, nb_start, nb_end);
}
