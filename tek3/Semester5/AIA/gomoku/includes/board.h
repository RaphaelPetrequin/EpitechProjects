#pragma once

#include <stddef.h>
#include <stdint.h>

#define MAX_BOARD_SIZE 100

/**
 * @brief Number of worker threads used when evaluating minimax root moves.
 */
#define MINIMAX_THREAD_COUNT 8

enum cell_state
{
    CELL_EMPTY = 0,
    CELL_ME = 1,
    CELL_OPPONENT = 2,
    CELL_SPECIAL = 3
};

typedef struct
{
    int size;
    int capacity;
    int *cells;
    uint64_t zobrist_hash;
} board_t;

void board_init(board_t *board);
void board_clear(board_t *board);
void board_cleanup(board_t *board);
int board_is_full(const board_t *board);
int board_resize(board_t *board, int size);
int board_inside(const board_t *board, int x, int y);
int board_cell_index(const board_t *board, int x, int y);
int board_place_stone(board_t *board, int x, int y, int value);
int board_select_random_move(const board_t *board, int *out_x, int *out_y);
int board_select_minimax_move(board_t *board, int depth, int *out_x, int *out_y);
