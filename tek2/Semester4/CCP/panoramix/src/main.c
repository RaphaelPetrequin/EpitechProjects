/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** main
*/

#include "main.h"
#include "error/error.h"
#include "druide/druide.h"
#include "villager/villager.h"

static void panoramix(panoramix_t *ctx)
{
    pthread_t druid_tid;

    pthread_create(&druid_tid, NULL, druid_thread, ctx);
    for (int i = 0; i < ctx->nb_villagers; i++) {
        init_villager(&ctx->villagers[i], ctx, i, ctx->nb_fights);
        pthread_create(
            &ctx->villagers[i].tid, NULL, vill_thread, &ctx->villagers[i]);
    }
    for (int i = 0; i < ctx->nb_villagers; i++)
        pthread_join(ctx->villagers[i].tid, NULL);
    pthread_join(druid_tid, NULL);
}

static void init(panoramix_t *ctx, char **av)
{
    ctx->nb_villagers = atoi(av[1]);
    ctx->pot_size = atoi(av[2]);
    ctx->nb_fights = atoi(av[3]);
    ctx->nb_refills = atoi(av[4]);
    ctx->current_pot = ctx->pot_size;
    ctx->ready_villagers = 0;
    ctx->villagers = malloc(sizeof(villager_t) * ctx->nb_villagers);
    pthread_mutex_init(&ctx->pot_mutex, NULL);
    pthread_mutex_init(&ctx->start_mutex, NULL);
    pthread_cond_init(&ctx->start_cond, NULL);
    sem_init(&ctx->pot_empty, 0, 0);
    sem_init(&ctx->pot_full, 0, 0);
}

int main(int ac, char **av)
{
    panoramix_t ctx;

    if (error_detected(ac, av))
        return 84;
    init(&ctx, av);
    panoramix(&ctx);
    free(ctx.villagers);
    return 0;
}
