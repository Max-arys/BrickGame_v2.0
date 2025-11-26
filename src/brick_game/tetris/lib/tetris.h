/**
 * @file
 * @brief Релизация игры тетрис.
 * Для обработки игрового поля используются 2 статической матрицы 10х20,
 * бекенд и фронтенд.
 */

#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

#include "../../brick_game_back.h"

// Количество очков для получения следующего уровня
#define NEW_LEVEL_TRESHOLD 600
#define MAX_LEVEL 10

#define SPEED 500  // Время задержки в милисекундах
#define SPEED_STEP 50

#define SIZE_BLOCK 4
#define SCORE_FILE "tetris_max_score.txt"

#define NOT_ACTION -21

#define START_BLOCK_Y -4
#define START_BLOCK_X 3

typedef enum {
  I_figure,
  O_figure,
  S_figure,
  Z_figure,
  T_figure,
  L_figure,
  J_figure
} Figure;

typedef enum { R0, R1, R2, R3 } Rotate_num;

typedef struct {
  const char **block;
  Figure block_type;
  Rotate_num r_num;
  int coord_y;
  int coord_x;
} Block_t;

typedef enum { MOVE_LEFT = -1, MOVE_RIGHT = 1 } Offset;

GameInfo_t *get_game_info();
int **get_game_field();
void update_level();
void handle_user_input(const int* action, GameInfo_t* info);
void start_game();
void terminate_game();

const char **get_figure(Figure f, Rotate_num r);

Block_t *get_curr_block();
Block_t *get_next_block();
int* get_curr_action();
int **get_next_render_block();
void generate_next_block();
void move_block_left();
void move_block_right();
void rotate_tetromino();
void shift_block();
void spawn_new_block();

void init_game();
void write_max_score();

void attach_block();
void consume_rows();
bool block_is_attached();

#endif
