/*
** EPITECH PROJECT, 2024
** B-CPE-200-STG-2-1-amazed-luca1.vancomerbeke
** File description:
** handle_moves
*/

#include "../include/my.h"

static void print_moves(int id_robot, char *name_node)
{
    my_putchar('P');
    my_put_nbr(id_robot);
    my_putchar('-');
    my_putstr(name_node);
    my_putchar(' ');
}

void handle_end_moves(link_t *end, link_t *current, link_t *start)
{
    end->node->occupied += 1;
    if (my_strcmp(current->next->node->name, start->node->name) == 0)
        current->next->node->occupied--;
    else
        current->next->node->occupied = 0;
    print_moves(current->next->node->id_robot, end->node->name);
}

void handle_start_moves(int *id_robot, link_t *current)
{
    (*id_robot)++;
    current->node->occupied = 1;
    current->node->id_robot = (*id_robot);
    current->next->node->occupied -= 1;
    print_moves(current->node->id_robot, current->node->name);
}

void handle_else_move(link_t *current)
{
    current->node->occupied = current->next->node->occupied;
    current->node->id_robot = current->next->node->id_robot;
    current->next->node->occupied = 0;
    print_moves(current->node->id_robot, current->node->name);
}

void move_robots(link_t *end, link_t *start, link_t *current, int *id_robot)
{
    if (my_strcmp(current->node->name, end->node->name) == 0
    && current->next->node->occupied != 0)
        handle_end_moves(end, current, start);
    if (my_strcmp(current->node->name, end->node->name) != 0
    && current->node->occupied == 0) {
        if (my_strcmp(current->next->node->name, start->node->name) == 0
        && start->node->occupied != 0)
            handle_start_moves(id_robot, current);
        if (my_strcmp(current->next->node->name, start->node->name) != 0
        && current->next->node->occupied != 0)
        handle_else_move(current);
    }
}

void handle_moves(context_t *ctxt)
{
    int nb_robots = ctxt->robots;
    link_t *end = find_the_node(&ctxt->paths->way, ctxt->end);
    link_t *start = find_the_node(&ctxt->paths->way, ctxt->start);
    link_t *current = ctxt->paths->way;
    int id_robot = 0;

    my_putstr("#moves\n");
    if (!start) {
        write(2, "error in parsing\n", 17);
        return;
    }
    start->node->occupied = nb_robots;
    while (end->node->occupied < ctxt->robots) {
        for (; current->next; current = current->next)
            move_robots(end, start, current, &id_robot);
        current = ctxt->paths->way;
        my_putchar('\n');
    }
}
