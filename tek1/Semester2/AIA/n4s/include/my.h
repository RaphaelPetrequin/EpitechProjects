/*
** EPITECH PROJECT, 2024
** B-AIA-200-STG-2-1-n4s-titouan.pradoura
** File description:
** my
*/

#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>


#ifndef MY_H_

    #define MY_H_

int start_sim_and_car(char **buf, size_t len);
int stop_car(char *buf, size_t len, int result);
int front_cleared(float *info, int limit, int face);
int manage_speed(float *info, char **buf);
float *parse_lidar(char *buf);
int manage_dir(char **buf, float *info);
int is_ended(char **buf);

int print_and_read(char *str, char **buf);
int print_and_read_value(char *str, float value, char **buf);

#endif /* !MY_H_ */
