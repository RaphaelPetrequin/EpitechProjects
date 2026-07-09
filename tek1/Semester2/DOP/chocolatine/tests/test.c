/*
** EPITECH PROJECT, 2024
** B-DOP-200-STG-2-1-chocolatine-raphael.petrequin
** File description:
** test
*/

#include <criterion/criterion.h>

Test(put_string_length, should_match_expected_length)
{
    char *str = "Hello world";
    int len = 11;

    cr_assert(strlen(str) == len);
}
