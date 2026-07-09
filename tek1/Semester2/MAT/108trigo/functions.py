##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-108trigo-raphael.petrequin
## File description:
## functions
##

from matrix import *
from maths import *

def exp_matrix(matrix):

    result = identity_matrix(len(matrix))
    term = identity_matrix(len(matrix))
    n = 1

    while True:

        term = scalar_multiply_matrix(1 / factorial(n), matrix_power(matrix, n))
        new_result = matrix_add(result, term)

        if frobenius_norm(matrix_subtract(new_result, result)) < 1e-10:
            break

        result = new_result
        n += 1

    return result


def sin_matrix(matrix):

    result = zero_matrix(len(matrix))
    sign = 1
    n = 1

    while True:

        term = scalar_multiply_matrix(sign / factorial(n), matrix_power(matrix, n))
        new_result = matrix_add(result, term)

        if frobenius_norm(matrix_subtract(new_result, result)) < 1e-10:
            break

        result = new_result
        sign *= -1
        n += 2

    return result


def sinh_matrix(matrix):

    result = zero_matrix(len(matrix))
    n = 1

    while True:

        term = scalar_multiply_matrix(1 / factorial(n), matrix_power(matrix, n))
        new_result = matrix_add(result, term)

        if frobenius_norm(matrix_subtract(new_result, result)) < 1e-10:
            break

        result = new_result
        n += 2

    return result

def cos_matrix(matrix):

    result = identity_matrix(len(matrix))
    sign = -1
    n = 2

    while True:

        term = scalar_multiply_matrix(sign / factorial(n), matrix_power(matrix, n))
        new_result = matrix_add(result, term)

        if frobenius_norm(matrix_subtract(new_result, result)) < 1e-10:
            break

        result = new_result
        sign *= -1
        n += 2

    return result


def cosh_matrix(matrix):

    result = identity_matrix(len(matrix))
    n = 2

    while True:

        term = scalar_multiply_matrix(1 / factorial(n), matrix_power(matrix, n))
        new_result = matrix_add(result, term)

        if frobenius_norm(matrix_subtract(new_result, result)) < 1e-10:
            break

        result = new_result
        n += 2

    return result
