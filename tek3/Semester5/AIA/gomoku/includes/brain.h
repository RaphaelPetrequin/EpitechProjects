#pragma once

#include <stdio.h>

#include "board.h"
#include "info.h"

#define INPUT_BUFFER_SIZE 1024

typedef struct
{
    board_t board;
    info_t info;
} brain_t;

void brain_init(brain_t *brain);
void brain_cleanup(brain_t *brain);
int brain_handle_command(brain_t *brain, char *line, FILE *stream);
