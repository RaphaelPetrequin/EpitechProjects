/*
** EPITECH PROJECT, 2024
** B-CPE-S2
** File description:
** amazed
*/

#include "../include/my.h"

int stock_file_in_array(context_t *ctxt)
{
    char *buff = NULL;
    size_t len = 0;
    int ret = 0;

    ret = getline(&buff, &len, stdin);
    if (ret <= 0)
        return 84;
    buff[my_strlen(buff) - 1] = '\0';
    add_node(&ctxt->input, buff);
    while (1) {
        ret = getline(&buff, &len, stdin);
        if (ret == -1)
            break;
        buff[my_strlen(buff) - 1] = '\0';
        add_node(&ctxt->input, buff);
    }
    return 0;
}

void init_context(context_t *ctxt)
{
    ctxt->robots = 0;
    ctxt->links = NULL;
    ctxt->tmpath = NULL;
    ctxt->start = NULL;
    ctxt->input = NULL;
    ctxt->end = NULL;
    ctxt->paths = malloc(sizeof(path_t));
    ctxt->paths->way = NULL;
    ctxt->paths->weight = -1;
    ctxt->paths->next = NULL;
}

int main(int ac, char **av)
{
    context_t *ctxt = malloc(sizeof(context_t));

    init_context(ctxt);
    if (ac != 1)
        return 84;
    stock_file_in_array(ctxt);
    parse_file(ctxt);
    if (error_handling(ctxt) == 84)
        return 84;
    if (pathfinding(ctxt) == 84)
        return 84;
    handle_moves(ctxt);
    return 0;
}
