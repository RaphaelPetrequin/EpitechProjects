/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD04am-raphael.petrequin
** File description:
** mul_div.c
*/

void mul_div_long(int a, int b, int *mul, int *div)
{
    *mul = a * b;
    *div = (b != 0) ? (a / b) : 42;
}

void mul_div_short(int *a, int *b)
{
    int res = (*a) * (*b);

    *b = (*b != 0) ? ((*a) / (*b)) : 42;
    *a = res;
}
