##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-110borwein-raphael.petrequin
## File description:
## functions
##

from borwein import borwein_function

'''
the midpoint rule approximates the area under a curve by dividing the integration 
interval into smaller segments and evaluating the function at the midpoint of each segment
'''

def midpoint_rule(n, a, b, num_intervals):
    width = (b - a) / num_intervals
    midpoint_sum = 0.0

    for i in range(num_intervals):
        midpoint = a + (i + 0.5) * width
        midpoint_sum += borwein_function(midpoint, n)

    return midpoint_sum * width
