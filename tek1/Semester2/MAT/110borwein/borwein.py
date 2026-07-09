##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-110borwein-raphael.petrequin
## File description:
## borwein
##

import math


def borwein_function(x, n):
    product = 1.0

    if (x == 0.0):
        return 1

    for k in range(n + 1):

        u = x / (2 * k + 1)

        denominator = u
        numerator = math.sin(u)
        quotient = numerator / denominator

        product *= quotient

    return product
