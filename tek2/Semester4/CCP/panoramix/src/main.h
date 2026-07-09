/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** main
*/

#ifndef MAIN_H_
    #define MAIN_H_

    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <pthread.h>
    #include <semaphore.h>

typedef struct villager villager_t;

typedef struct panoramix {
    int nb_villagers;
    int pot_size;
    int nb_fights;
    int nb_refills;
    int current_pot;
    int ready_villagers;
    villager_t *villagers;
    pthread_mutex_t pot_mutex;
    pthread_mutex_t start_mutex;
    pthread_cond_t start_cond;
    sem_t pot_empty;
    sem_t pot_full;
} panoramix_t;

#endif /* MAIN_H_ */
