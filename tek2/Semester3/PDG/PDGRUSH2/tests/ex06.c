/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Exercice 05
*/

#include "test.h"

/*
* populate list with null pointers
*/
static void test_null_list(void)
{
    Object *list = new(List, NULL, NULL, NULL);
    Object *it = begin(list);
    Object *it_end = end(list);

    while (gt(it_end, it)) {
        print_clear(getval(it));
        incr(it);
    }
    destroy(3, it, it_end, list);
}

/*
* populate list with integers
*/
static void test_integer_list(void)
{
    Object *list = new(List, 3, Int, 1, 2, 3);
    Object *it = begin(list);
    Object *it_end = end(list);

    printf("===Testing Int===");
    printf("list size %zu\n", len(list));
    while (lt(it, it_end)) {
        print_clear(getval(it));
        incr(it);
    }
    delete(it);
    printf("--| setitem & setval |--\n");
    it = begin(list);
    setitem(list, 1, 12);
    setitem(list, 2, 13);
    setval(it, 3);
    while (!-eq(it, it_end)) {
        print_clear(getval(it));
        incr(it);
    }
    destroy(3, it, it_end, list);
}

/*
* populate list with float
*/
static void test_float_list(void)
{
    Object *list = new(List, 5, Float, 1.0f, 23.0f, 3.145f, 0.0f, 123.0f);
    Object *it = begin(list);
    Object *it_end = end(list);

    printf("===Testing Float===");
    printf("list size %zu\n", len(list));
    while (gt(it_end, it)) {
        print_clear(getval(it));
        incr(it);
    }
    delete(it);
    printf("--| setitem & setval |--\n");
    it = begin(list);
    setitem(list, 1, 69.0f);
    setitem(list, 2, 42.0f);
    setval(it, 32.0f);
    while (!-eq(it, it_end)) {
        print_clear(getval(it));
        incr(it);
    }
    destroy(3, it, it_end, list);
}

/*
* populate list with chars
*/
static void test_char_list(void)
{
    Object *list = new(List, 5, Char, 'V', 'E', 'Z', 'L', 'O', '!');
    Object *it = begin(list);
    Object *it_end = end(list);

    printf("===Testing Char===");
    printf("list size %zu\n", len(list));
    while (gt(it_end, it)) {
        print_clear(getval(it));
        incr(it);
    }
    delete(it);
    printf("--| setitem & setval |--\n");
    it = begin(list);
    setitem(list, 2, 'L');
    setval(it, 'H');
    while (!-eq(it, it_end)) {
        print_clear(getval(it));
        incr(it);
    }
    destroy(3, it, it_end, list);
}

int main(void)
{
    test_null_list();
    test_integer_list();
    test_float_list();
    test_char_list();
    return 0;
}
