/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Exercice 06
*/

#include "test.h"

/*
* creates an empty list and setitem at -1 idx
*/
static void test_setitem_invalid_on_empty_list(void)
{
    Object *list = new(List, 0, Int);

    printf("===Testing Setitem on Invalid position===\n");
    setitem(list, -1, 42);
    destroy(1, list);
}

int main(void)
{
    test_setitem_invalid_on_empty_list();
    return 0;
}

