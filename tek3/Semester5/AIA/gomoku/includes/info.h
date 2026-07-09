#pragma once

typedef struct
{
    long timeout_turn;
    long timeout_match;
    long max_memory;
    long time_left;
    int game_type;
    int rule;
} info_t;

void info_reset(info_t *info);
void info_update(info_t *info, const char *key, const char *value);
