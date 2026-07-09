/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** villager
*/

#include "villager.h"

void print_villager_msg(villager_t *v, const char *msg)
{
    printf("Villager %d: %s\n", v->id, msg);
}

void drink(villager_t *v)
{
    char msg[100];

    pthread_mutex_lock(&v->ctx->pot_mutex);
    if (v->ctx->current_pot <= 0) {
        pthread_mutex_unlock(&v->ctx->pot_mutex);
        v->print_msg(v, "Hey Pano wake up! We need more potion.");
        sem_post(&v->ctx->pot_empty);
        sem_wait(&v->ctx->pot_full);
        pthread_mutex_lock(&v->ctx->pot_mutex);
        v->ctx->current_pot--;
    }
    sprintf(msg,
        "I need a drink... I see %d servings left.", v->ctx->current_pot);
    v->print_msg(v, msg);
    v->ctx->current_pot--;
    pthread_mutex_unlock(&v->ctx->pot_mutex);
}

void fight(villager_t *v, int fight_num)
{
    int fights_left = v->nb_fights - fight_num - 1;
    char msg[50];

    sprintf(msg, "Take that roman scum! Only %d left.", fights_left);
    v->print_msg(v, msg);
    sleep(1);
}

void *vill_thread(void *arg)
{
    villager_t *v = (villager_t *)arg;

    pthread_mutex_lock(&v->ctx->start_mutex);
    v->ctx->ready_villagers++;
    if (v->ctx->ready_villagers == v->ctx->nb_villagers)
        pthread_cond_broadcast(&v->ctx->start_cond);
    else
        pthread_cond_wait(&v->ctx->start_cond, &v->ctx->start_mutex);
    pthread_mutex_unlock(&v->ctx->start_mutex);
    v->print_msg(v, "Going into battle!");
    for (int i = 0; i < v->nb_fights; i++) {
        v->drink(v);
        v->fight(v, i);
    }
    v->print_msg(v, "I'm going to sleep now.");
    return NULL;
}

void init_villager(villager_t *v, panoramix_t *ctx, int id, int fights)
{
    v->id = id;
    v->nb_fights = fights;
    v->print_msg = print_villager_msg;
    v->drink = drink;
    v->fight = fight;
    v->ctx = ctx;
}
