/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Exercice 06
*/

#include "test.h"

/*
* creates an empty list and getitem at out of range idx
*/
static void test_invalid_index(void)
{
    Object *list = new(List, 3, Int, 1, 2, 3);

    printf("===Testing getitem Invalid Index===\n");
    print_clear(getitem(list, 10));
    destroy(1, list);
}

int main(void)
{
    test_invalid_index();
    return 0;
}

