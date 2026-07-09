##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-110borwein-raphael.petrequin
## File description:
## trapezoidal
##

from borwein import borwein_function

'''
the trapezoidal rule approximates the area under a curve by dividing the integration 
interval into smaller segments and approximating each segment with a trapezoid
'''

def trapezoidal_rule(n, a, b, num_intervals):
    width = (b - a) / num_intervals
    sum_area = 0.0

    for i in range(num_intervals):
        x0 = a + i * width
        x1 = a + (i + 1) * width
        width_divide = width / 2

        area = (borwein_function(x0, n) + borwein_function(x1, n)) * width_divide
        sum_area += area

    return sum_area
