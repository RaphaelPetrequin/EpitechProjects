/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** druide
*/

#include "druide.h"

void *druid_thread(void *arg)
{
    panoramix_t *ctx = (panoramix_t *)arg;

    printf("Druid: I'm ready... but sleepy...\n");
    while (ctx->nb_refills > 0) {
        sem_wait(&ctx->pot_empty);
        pthread_mutex_lock(&ctx->pot_mutex);
        if (ctx->current_pot <= 0 && ctx->nb_refills > 0) {
            ctx->current_pot = ctx->pot_size;
            ctx->nb_refills--;
            printf("Druid: Ah! Yes, yes, I'm awake! Working on it! "
                "Beware I can only make %d more refills after this one.\n",
                ctx->nb_refills);
            sem_post(&ctx->pot_full);
        }
        pthread_mutex_unlock(&ctx->pot_mutex);
        if (ctx->nb_refills <= 0)
            break;
    }
    printf("Druid: I'm out of viscum. I'm going back to... zZz\n");
    return NULL;
}
