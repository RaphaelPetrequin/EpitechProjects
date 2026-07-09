#include "info.h"

#include <stdlib.h>
#include <string.h>

/**
 * @brief Reset all info_t fields to unknown defaults.
 *
 * @param info Info structure to initialize.
 */
void info_reset(info_t *info)
{
    if (!info)
    {
        return;
    }

    info->timeout_turn = -1;
    info->timeout_match = -1;
    info->max_memory = -1;
    info->time_left = -1;
    info->game_type = -1;
    info->rule = -1;
}

/**
 * @brief Store a numeric INFO key/value pair in the info_t structure.
 *
 * Supported keys include timeout_turn, timeout_match, max_memory, time_left,
 * game_type, and rule.
 *
 * @param info Target info structure.
 * @param key INFO key string.
 * @param value Value string to parse into an integer.
 */
void info_update(info_t *info, const char *key, const char *value)
{
    if (!info || !key || !value)
    {
        return;
    }

    if (strcmp(key, "timeout_turn") == 0)
    {
        info->timeout_turn = atol(value);
    }
    else if (strcmp(key, "timeout_match") == 0)
    {
        info->timeout_match = atol(value);
    }
    else if (strcmp(key, "max_memory") == 0)
    {
        info->max_memory = atol(value);
    }
    else if (strcmp(key, "time_left") == 0)
    {
        info->time_left = atol(value);
    }
    else if (strcmp(key, "game_type") == 0)
    {
        info->game_type = atoi(value);
    }
    else if (strcmp(key, "rule") == 0)
    {
        info->rule = atoi(value);
    }
}
