/*
** EPITECH PROJECT, 2023
** UNIT_TEST_MINIPRINTF
** File description:
** Tests the fct mini_printf
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../includes/my.h"

void redirect_all_std ( void )
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(mini_printf, simple_string, .init=redirect_all_std)
{
    char str[6] = "world";

    mini_printf("hello world");
    cr_assert_stdout_eq_str("hello world");
}

Test(mini_printf, str_in_string, .init=redirect_all_std)
{
    char str[] = "world";

    mini_printf("Hello %s\n", str);
    cr_assert_stdout_eq_str("Hello world\n");
}

Test(mini_printf, int_in_string, .init=redirect_all_std)
{
    int nb = 21;

    mini_printf("If you multiple %d by %d, the result is %i.\n", nb, 2, nb * 2);
    cr_assert_stdout_eq_str("If you multiple 21 by 2, the result is 42.\n");
}

Test(mini_printf, str_modulo_int_in_string, .init=redirect_all_std)
{
    char str[] = "Epitech";

    mini_printf("The word %%%s%% has %i characters.\n", str, my_strlen(str));
    cr_assert_stdout_eq_str("The word %Epitech% has 7 characters.\n");
}

Test(mini_printf, intneg_in_string, .init=redirect_all_std)
{
    int nb = -21;

    mini_printf("If you cheat, you got a %d.", nb);
    cr_assert_stdout_eq_str("If you cheat, you got a -21.");
}

Test(mini_printf, char_in_string, .init=redirect_all_std)
{
    char c = 'A';

    mini_printf("J'ai eu grade %c", c);
    cr_assert_stdout_eq_str("J'ai eu grade A");
}
