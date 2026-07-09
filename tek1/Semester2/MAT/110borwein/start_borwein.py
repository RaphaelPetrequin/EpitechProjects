##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-110borwein-raphael.petrequin
## File description:
## borwein
##

import math
from midpoint import midpoint_rule
from trapezoidal import trapezoidal_rule
from simpson import simpson_rule

def start_borwein(n):
    i_midpoint = midpoint_rule(n, 0, 5000, 10000)
    i_trapezoidal = trapezoidal_rule(n, 0, 5000, 10000)
    i_simpson = simpson_rule(n, 0, 5000, 10000)

    pi_half = math.pi / 2
    d_midpoint = abs(i_midpoint - pi_half)
    d_trapezoidal = abs(i_trapezoidal - pi_half)
    d_simpson = abs(i_simpson - pi_half)

    print(f"Midpoint:\nI{n} = {i_midpoint:.10f}")
    print(f"diff = {d_midpoint:.10f}\n")

    print(f"Trapezoidal:\nI{n} = {i_trapezoidal:.10f}")
    print(f"diff = {d_trapezoidal:.10f}\n")

    print(f"Simpson:\nI{n} = {i_simpson:.10f}")
    print(f"diff = {d_simpson:.10f}\n")
