#include "tetris.h"

static void update_info(GameInfo_t* info);
void handle_user_input(const int* action, GameInfo_t* info);
static void copy_matrix(int** dest, const int** src, int rows, int cols);
static void copy_block(int** dest, const char** src, int rows, int cols);
static void fill_matrix(int rows, int cols, int** matrix, int filler);
static int read_max_score();
static unsigned long long current_time_millis();

/**
 * @brief Обновляет состояние игры
 * @return Актуальные данные об игре
 */
GameInfo_t updateCurrentState() {
  static bool first_call = true;
  static unsigned long long last_auto_move = 0;
  GameInfo_t* info = get_game_info();
  int* action = get_curr_action();

  if (first_call) {
    srand(time(NULL));
    init_game();
    first_call = false;
    last_auto_move = current_time_millis();
    update_info(info);
  }

  handle_user_input(action, info);

  if (info->pause == Active_g) {
    unsigned long long current_time = current_time_millis();
    if (current_time - last_auto_move >= (unsigned long long)info->speed) {
      shift_block();
      update_info(info);
      last_auto_move = current_time;
    }
  }

  *action = NOT_ACTION;

  return *info;
}

void userInput(UserAction_t action, bool hold) {
  (void)hold;
  if (action >= Start && action <= Action) {
    int* curr_action = get_curr_action();
    *curr_action = action;
  }
}

static void update_info(GameInfo_t* info) {
  int** game_field = get_game_field();
  const Block_t* game_block = get_curr_block();

  copy_block(info->next, get_next_block()->block, SIZE_BLOCK, SIZE_BLOCK);
  copy_matrix(info->field, (const int**)game_field, FIELD_H, FIELD_W);

  for (int i = 0; i < SIZE_BLOCK; ++i) {
    for (int j = 0; j < SIZE_BLOCK; ++j) {
      int new_y = game_block->coord_y + i;
      int new_x = game_block->coord_x + j;
      if ((game_block->block[i][j] == 1) && (new_y >= 0) && (new_y < FIELD_H)) {
        info->field[new_y][new_x] = 1;
      }
    }
  }
}

void handle_user_input(const int* action, GameInfo_t* info) {
  if ((info->pause == Start_g) && (*action == Start)) {
    start_game();
    update_info(info);
  } else if ((*action == Pause) && (info->pause == Active_g)) {
    info->pause = Pause_g;
  } else if ((*action == Pause) && (info->pause == Pause_g)) {
    info->pause = Active_g;
  } else if ((*action == Left) && (info->pause == Active_g)) {
    move_block_left();
    update_info(info);
  } else if ((*action == Right) && (info->pause == Active_g)) {
    move_block_right();
    update_info(info);
  } else if ((*action == Down) && (info->pause == Active_g)) {
    shift_block();
    update_info(info);
  } else if ((*action == Action) && (info->pause == Active_g)) {
    rotate_tetromino();
    update_info(info);
  } else if (*action == Terminate) {
    terminate_game();
    update_info(info);
  } else if (info->pause == Game_over_g) {
    write_max_score();
    init_game();
    update_info(info);
  }
}

void start_game() {
  GameInfo_t* info = get_game_info();
  info->pause = Active_g;
}

void terminate_game() {
  write_max_score();
  init_game();
}

static int** get_render_field() {
  static int field[FIELD_H][FIELD_W] = {0};
  static int* rows[FIELD_H];

  static bool first_call = true;
  if (first_call) {
    for (int i = 0; i < FIELD_H; ++i) {
      rows[i] = field[i];
    }
    first_call = false;
  }

  return rows;
}

int** get_game_field() {
  static int field[FIELD_H][FIELD_W] = {0};
  static int* rows[FIELD_H];

  static bool first_call = true;
  if (first_call) {
    for (int i = 0; i < FIELD_H; ++i) {
      rows[i] = field[i];
    }
    first_call = false;
  }

  return rows;
}

int* get_curr_action() {
  static int action = NOT_ACTION;
  return &action;
}

GameInfo_t* get_game_info() {
  static GameInfo_t game_info;
  return &game_info;
}

void init_game() {
  GameInfo_t* game_info = get_game_info();
  game_info->field = get_render_field();
  int** game_field = get_game_field();

  fill_matrix(FIELD_H, FIELD_W, game_info->field, 0);
  fill_matrix(FIELD_H, FIELD_W, game_field, 0);
  generate_next_block();
  spawn_new_block();

  game_info->next = get_next_render_block();
  game_info->high_score = read_max_score();
  game_info->score = 0;
  game_info->level = 1;
  game_info->speed = SPEED;
  game_info->pause = Start_g;
}

void update_level() {
  GameInfo_t* info = get_game_info();

  int new_level = info->score / NEW_LEVEL_TRESHOLD + 1;
  if (new_level > MAX_LEVEL) {
    new_level = MAX_LEVEL;
  }
  info->speed -= (new_level - info->level) * SPEED_STEP;
  info->level = new_level;
}

/**
 * @brief Заполняет матрицу указанными значениями
 * @param rows Количество рядов в матрице
 * @param cols Количество столбцов в матрице
 * @param matrix Матрица
 * @param filler Значение для заполнения
 */
static void fill_matrix(int rows, int cols, int** matrix, int filler) {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      matrix[i][j] = filler;
    }
  }
}

static void copy_matrix(int** dest, const int** src, int rows, int cols) {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      dest[i][j] = src[i][j];
    }
  }
}

static void copy_block(int** dest, const char** src, int rows, int cols) {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      dest[i][j] = src[i][j];
    }
  }
}

static unsigned long long current_time_millis() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (unsigned long long)(tv.tv_sec) * 1000 +
         (unsigned long long)(tv.tv_usec) / 1000;
}

/**
 * @brief Чтение максимального счета игры из файла, если файла нет то он бедет
 * создан.
 * @return Максимальный счет
 */
static int read_max_score() {
  int high_score = 0;
  FILE* file = fopen(SCORE_FILE, "rb");

  if (file != NULL) {
    if (fread(&high_score, sizeof(int), 1, file) != 1) {
      high_score = 0;
    }
    fclose(file);
  }

  return high_score;
}

/**
 * @brief Запись максимального счета. Если текущий счет больше счета в файле,
 * в файл будет записан текущий счет.
 */
void write_max_score() {
  GameInfo_t const* info = get_game_info();

  if (info->score >= info->high_score) {
    FILE* file;
    file = fopen(SCORE_FILE, "wb");
    if (file != NULL) {
      fwrite(&info->score, sizeof(int), 1, file);
      fclose(file);
    }
  }
}
