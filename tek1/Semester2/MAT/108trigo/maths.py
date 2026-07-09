##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-108trigo-raphael.petrequin
## File description:
## maths
##

def factorial(n):

    return 1 if n == 0 else n * factorial(n - 1)


def sqrt(n):

    return n ** 0.5


def frobenius_norm(A):

    return sqrt(sum(sum(a_ij**2 for a_ij in row) for row in A))

