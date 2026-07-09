/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** villager
*/

#ifndef VILLAGER_H
    #define VILLAGER_H

    #include "../main.h"

typedef struct villager {
    int id;
    int nb_fights;
    pthread_t tid;
    struct panoramix *ctx;

    void (*print_msg)(struct villager *v, const char *msg);
    void (*drink)(struct villager *v);
    void (*fight)(struct villager *v, int fight_num);
} villager_t;

void init_villager(villager_t *v, panoramix_t *ctx, int id, int fights);
void *vill_thread(void *arg);
void print_villager_msg(villager_t *v, const char *msg);
void drink(villager_t *v);
void fight(villager_t *v, int fight_num);

#endif /* VILLAGER_H */
