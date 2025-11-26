#include "tetris.h"

static bool can_rotate_block(const Block_t* new_block);
static void move_horizontal(Offset side);
static bool can_move_gorisontal(Offset side);

Block_t* get_curr_block() {
  static Block_t block = {0};
  return &block;
}

Block_t* get_next_block() {
  static Block_t block = {0};
  return &block;
}

int** get_next_render_block() {
  static int block[SIZE_BLOCK][SIZE_BLOCK] = {0};
  static int* row_ptrs[SIZE_BLOCK];
  static bool initialized = false;

  if (!initialized) {
    for (int i = 0; i < SIZE_BLOCK; ++i) {
      row_ptrs[i] = block[i];
    }
    initialized = true;
  }

  return row_ptrs;
}

/**
 * @brief Проверяет, достиг ли текущий блок препятствия (дна или других блоков),
 * может ли он двигаться дальше
 * @return true - блок достиг препятствия и не может двигаться вниз
 */
bool block_is_attached() {
  int** field = get_game_field();
  const Block_t* block = get_curr_block();
  bool attached = false;

  for (int i = 0; i < SIZE_BLOCK; ++i) {
    for (int j = 0; j < SIZE_BLOCK; ++j) {
      int new_y = block->coord_y + 1 + i;
      int new_x = block->coord_x + j;

      if (block->block[i][j] == 1) {
        if (new_y >= FIELD_H) {
          attached = true;
        } else if ((new_y >= 0) && (field[new_y][new_x] == 1)) {
          attached = true;
        }
      }
    }
  }

  return attached;
}

/**
 * @brief Получает вариант фигуры повернутой на 90 градусов по часовой стрелке.
 */
void rotate_tetromino() {
  Block_t* block = get_curr_block();
  Block_t tmp_block = *block;

  Rotate_num rotate = (tmp_block.r_num + 1) % 4;
  tmp_block.block = get_figure(tmp_block.block_type, rotate);
  tmp_block.r_num = rotate;
  if (can_rotate_block(&tmp_block)) *block = tmp_block;
}

/**
 * @brief Проверяет возможен ли поворот фигуры
 * @param block Фигура тетрамино
 * @return true если поворот возможен
 */
static bool can_rotate_block(const Block_t* block) {
  bool can_rotate = true;
  int** field = get_game_field();

  for (int i = 0; i < SIZE_BLOCK; ++i) {
    for (int j = 0; j < SIZE_BLOCK; ++j) {
      int cell_y = block->coord_y + i;
      int cell_x = block->coord_x + j;

      if ((block->block[i][j] == 1) && ((cell_x < 0) || (cell_x >= FIELD_W))) {
        can_rotate = false;
      } else if ((cell_x >= 0) && (cell_x < FIELD_W) && (cell_y >= 0)) {
        if ((block->block[i][j] + field[cell_y][cell_x]) == 2) {
          can_rotate = false;
        }
      }
    }
  }

  return can_rotate;
}

/**
 * @brief Прикрепляет фигуру к игровому полю.
 */
void attach_block() {
  Block_t* block = get_curr_block();
  GameInfo_t* info = get_game_info();
  int** curr_field = get_game_field();

  bool game_over = false;

  for (int i = 0; i < SIZE_BLOCK; ++i) {
    for (int j = 0; j < SIZE_BLOCK; ++j) {
      int cel_y = block->coord_y + i;
      int cel_x = block->coord_x + j;

      if ((cel_y >= 0) && (cel_y < FIELD_H) && (cel_x >= 0) &&
          (cel_x < FIELD_W) && (block->block[i][j] == 1)) {
        curr_field[cel_y][cel_x] = 1;
      } else if ((block->block[i][j] == 1) && (cel_y < 0)) {
        game_over = true;
      }
    }
  }

  if (game_over == true) {
    info->pause = Game_over_g;
  } else {
    consume_rows();
  }
}

/**
 * @brief Убирает полностью заполненый ряд и подсчитывает заработанные очки
 */
void consume_rows() {
  GameInfo_t* info = get_game_info();
  int** cur_field = get_game_field();

  int consumed_rows = 0;

  for (int i = FIELD_H - 1; i > 0; i--) {
    int count_blocks = 0;
    for (int j = 0; j < FIELD_W; ++j) {
      count_blocks += cur_field[i][j];
    }

    if (count_blocks == FIELD_W) {
      for (int z = i; z > 0; z--) {
        for (int j = 0; j < FIELD_W; ++j) {
          cur_field[z][j] = cur_field[z - 1][j];
        }
      }
      ++i;
      consumed_rows++;
    }
  }

  if (consumed_rows == 1) {
    info->score += 100;
  } else if (consumed_rows == 2) {
    info->score += 300;
  } else if (consumed_rows == 3) {
    info->score += 700;
  } else if (consumed_rows == 4) {
    info->score += 1500;
  }

  if (info->score > info->high_score) info->high_score = info->score;
  update_level();
}

void move_block_left() { move_horizontal(MOVE_LEFT); }

void move_block_right() { move_horizontal(MOVE_RIGHT); }

static void move_horizontal(Offset side) {
  Block_t* block = get_curr_block();
  bool can_move_side = can_move_gorisontal(side);

  if (can_move_side == true) {
    (block->coord_x) += side;
  }
}

static bool can_move_gorisontal(Offset side) {
  const Block_t* block = get_curr_block();
  int** field = get_game_field();
  bool can_move_side = true;
  for (int i = 0; i < SIZE_BLOCK; ++i) {
    for (int j = 0; j < SIZE_BLOCK; ++j) {
      int cel_y = block->coord_y + i;
      int cel_x = block->coord_x + j + side;

      if ((block->block[i][j] == 1) && (cel_x >= FIELD_W || cel_x < 0)) {
        can_move_side = 0;
      } else if ((cel_x < FIELD_W) && (cel_y >= 0)) {
        if ((block->block[i][j] + field[cel_y][cel_x]) == 2) {
          can_move_side = 0;
        }
      }
    }
  }
  return can_move_side;
}

/**
 * @brief Сдвигает текущий блок тетрамино вниз на одну клетку
 */
void shift_block() {
  Block_t* block = get_curr_block();

  bool attached = block_is_attached();
  if (attached == false) {
    (block->coord_y)++;
  } else {
    attach_block();
    spawn_new_block();
  }
}

void spawn_new_block() {
  Block_t* block = get_curr_block();
  const Block_t* nex_block = get_next_block();

  *block = *nex_block;
  generate_next_block();

  block->coord_y = START_BLOCK_Y;
  block->coord_x = START_BLOCK_X;
}

void generate_next_block() {
  Figure block_type = rand() % 7;
  Block_t* block = get_next_block();

  block->block = get_figure(block_type, R0);
  block->block_type = block_type;
  block->r_num = R0;
}
