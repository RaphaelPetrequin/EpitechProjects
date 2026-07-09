/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-amazed-luca1.vancomerbeke
** File description:
** handle_errors
*/

#include "../include/my.h"

int handle_nb_robots(input_t *tmp, context_t *ctxt, int *cpt)
{
    for (; tmp->line[0] == '#'; tmp = tmp->next)
        (*cpt)++;
    if (tmp->line[0] == '0')
        return 84;
    for (int i = 0; tmp->line[i] != '\0'; i++)
        if (tmp->line[i] < '0' || tmp->line[i] > '9')
            return 84;
    ctxt->robots = my_getnbr(tmp->line);
    return 0;
}

int parse_start(input_t *tmp, context_t *ctxt)
{
    char *start;

    if (tmp->line == NULL)
        return 84;
    for (int i = 0; tmp->line[i] != '\0'; i++) {
        if (tmp->line[i] == ' ') {
            start = my_strdup(tmp->line);
            start[i] = '\0';
            ctxt->start = my_strdup(start);
            return 0;
        }
    }
    return 84;
}

int handle_start(input_t *tmp, context_t *ctxt, int *nb_start)
{
    if (my_strncmp(tmp->line, "##start", 5) == 0) {
        (*nb_start)++;
        if (*nb_start != 1)
            return 84;
        if (tmp->next != NULL) {
            tmp = tmp->next;
            return parse_start(tmp, ctxt);
        }
    }
    return 0;
}

int parse_end(input_t *tmp, context_t *ctxt)
{
    char *end;

    if (tmp->line == NULL)
        return 84;
    for (int i = 0; tmp->line[i] != '\0'; i++) {
        if (tmp->line[i] == ' ') {
            end = my_strdup(tmp->line);
            end[i] = '\0';
            ctxt->end = my_strdup(end);
            return 0;
        }
    }
    return 84;
}

int handle_end(input_t *tmp, context_t *ctxt, int *nb_end)
{
    if (my_strncmp(tmp->line, "##end", 5) == 0) {
        (*nb_end)++;
        if (*nb_end != 1)
            return 84;
        if (tmp->next != NULL) {
            tmp = tmp->next;
            return parse_end(tmp, ctxt);
        }
    }
    return 0;
}
