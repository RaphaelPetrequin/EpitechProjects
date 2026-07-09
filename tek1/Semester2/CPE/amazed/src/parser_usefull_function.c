/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-amazed-luca1.vancomerbeke
** File description:
** parser_usefull_function
*/

#include "../include/my.h"

int size_tab(input_t *head, input_t *tmp_scd)
{
    int i = 0;

    while (tmp_scd != NULL) {
        i++;
        tmp_scd = tmp_scd->next;
    }
    tmp_scd = head;
    return i;
}

char **fill_tab(char **tab, input_t *tmp_scd)
{
    int i = 0;

    while (tmp_scd != NULL) {
        if (tmp_scd->line[0] != '#' || (my_strcmp(tmp_scd->line, "##start")
        == 0 || my_strcmp(tmp_scd->line, "##end") == 0)) {
            tab[i] = tmp_scd->line;
            i++;
        }
        tmp_scd = tmp_scd->next;
    }
    tab[i] = NULL;
    return tab;
}

int number_of_element(char *str)
{
    char **tab = NULL;
    int i;

    tab = my_str_to_word_array_condition(str, " ");
    for (i = 0; tab[i] != NULL; i++);
    if (i <= 2) {
        return 1;
    } else
        return 0;
}

int name_position(char **tab)
{
    int i = 0;

    for (int p = 0; tab[p] != NULL; p++) {
        if (tab[p][0] == '#')
            continue;
        if (number_of_element(tab[p]) == 1)
            continue;
        i++;
    }
    return i;
}

char **fill_array(char **tab, char **array)
{
    int i = 0;

    for (int p = 0; tab[p] != NULL; p++) {
        if (tab[p][0] != '#' && number_of_element(tab[p]) == 0) {
            array[i] = tab[p];
            i++;
        }
    }
    array[i] = NULL;
    return array;
}
