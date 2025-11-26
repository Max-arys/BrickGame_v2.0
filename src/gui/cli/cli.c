#include "cli.h"

static GameInterface_t load_game(const char* libname);
static void unload_game(GameInterface_t* game);
static WINDOW* get_window_field();
static WINDOW* get_window_params();
static WINDOW* get_window_status();
static void render_field(const GameInfo_t* info, WINDOW* field);
static void render_params(const GameInfo_t* info, WINDOW* params_window);
static void render_status_game(const StatusGame_t stat, WINDOW* win_stat);
static void process_user_input(int key, void (*userInput)(UserAction_t, bool));

void init_ncurses(void) {
  initscr();  // Инициализация ncurses, создание stdscr (стандартного экрана)
  cbreak();  // Отключает буферизацию ввода, символы доступны сразу
  noecho();  // Отключает автоматический вывод набираемых символов
  // Включает обработку функциональных клавиш (стрелки, ...)
  keypad(stdscr, true);
  curs_set(0);  // Курсор (0 - невидимый, 1 - нормальный, 2 - очень видимый)
}

void show_main_enu() {
  clear();
  mvprintw(1, 7, "BrickGame v2.0");
  mvprintw(3, 1, "Tetris - Enter \'1\' for start");
  mvprintw(4, 1, "Snake  - Enter \'2\' for start");
  mvprintw(6, 1, "Exit   - Enter \'Esc\'");
  refresh();
}

/**
 * @brief Основной игровой цикл
 * @param lib_name Путь к библиотеке с игровой логикой
 */
void game_loop(const char* lib_name) {
  GameInterface_t game = load_game(lib_name);
  GameInfo_t info = game.updateCurrentState();
  WINDOW* field_window = get_window_field();
  WINDOW* params_window = get_window_params();
  WINDOW* win_stat = get_window_status();

  clear();
  nodelay(stdscr, TRUE);  // Неблокирующий режим ввода

  render_field(&info, field_window);
  render_params(&info, params_window);
  render_status_game(info.pause, win_stat);

  int key = -1;
  while (key != STOP_LOOP) {
    key = getch();
    process_user_input(key, game.userInput);
    info = game.updateCurrentState();
    render_field(&info, field_window);
    render_params(&info, params_window);

    if (info.pause == Start_g || info.pause == Pause_g || info.pause == Win_g) {
      render_status_game(info.pause, win_stat);
    } else if (info.pause == Game_over_g) {
      render_status_game(info.pause, win_stat);
      napms(2000);
    }

    if (key == ESC) key = STOP_LOOP;
    napms(GAME_DELAY);
  }

  nodelay(stdscr, FALSE);
  unload_game(&game);
  delwin(field_window);
  delwin(params_window);
  delwin(win_stat);
}

/**
 * @brief Обрабатывает пользовательский ввод и передает действия в игровой
 * движок
 * @param key Код нажатой клавиши
 * @param userInput Указатель на функцию обработки ввода игрового движка
 * @return True если ключ соответствует управляющему символу
 */
static void process_user_input(int key, void (*userInput)(UserAction_t, bool)) {
  if (key == START_BUTTON1 || key == START_BUTTON2) userInput(Start, FALSE);
  if (key == PAUSE_BUTTON) userInput(Pause, FALSE);
  if (key == ESC) userInput(Terminate, FALSE);
  if (key == KEY_LEFT) userInput(Left, FALSE);
  if (key == KEY_RIGHT) userInput(Right, FALSE);
  if (key == KEY_UP) userInput(Up, FALSE);
  if (key == KEY_DOWN) userInput(Down, FALSE);
  if (key == ACTION_BUTTON) userInput(Action, FALSE);
}

/**
 * @brief Загружает игровую библиотеку и получает указатели на функции
 * @param libname Путь к динамической библиотеке с игровой логикой
 * @return Структура с указателями на функции библиотеки
 *
 * @note Использует ленивую загрузку (RTLD_LAZY) - символы разрешаются при
 * первом использовании
 */
static GameInterface_t load_game(const char* libname) {
  GameInterface_t game = {NULL, NULL, NULL};

  game.library_handle = dlopen(libname, RTLD_LAZY);
  if (!game.library_handle) {
    fprintf(stderr, "\nError loading library %s: %s\n", libname, dlerror());
    return game;
  }

  game.userInput = (userInput_t)dlsym(game.library_handle, "userInput");
  game.updateCurrentState =
      (updateCurrentState_t)dlsym(game.library_handle, "updateCurrentState");
  return game;
}

/**
 * @brief Выгружает игровую библиотеку и обнуляет указатели
 * @param game Указатель на структуру с игровым интерфейсом
 */
static void unload_game(GameInterface_t* game) {
  if (game && game->library_handle) {
    dlclose(game->library_handle);
    game->library_handle = NULL;
    game->userInput = NULL;
    game->updateCurrentState = NULL;
  }
}

static WINDOW* get_window_field() {
  WINDOW* field = newwin(FIELD_H + 2, WIDTH_CELL * FIELD_W + 2, 0, 0);
  return field;
}

static WINDOW* get_window_params() {
  WINDOW* window_params =
      newwin(FIELD_H + 2, 2 * FIELD_W, 0, WIDTH_CELL * FIELD_W + 4);
  return window_params;
}

static WINDOW* get_window_status() {
  WINDOW* window_status = newwin(3, 11, 9, WIDTH_CELL * FIELD_W / 2 - 5);
  return window_status;
}

static void render_field(const GameInfo_t* info, WINDOW* field) {
  werase(field);
  box(field, 0, 0);

  for (int i = 0; i < FIELD_H; ++i) {
    for (int j = 0; j < FIELD_W; ++j) {
      if (info->field[i][j] == 1) {
        mvwprintw(field, i + 1, WIDTH_CELL * j + 1, FILLER_CELL);
      } else {
      }
    }
  }

  wrefresh(field);
}

static void render_status_game(const StatusGame_t stat, WINDOW* win_stat) {
  werase(win_stat);
  box(win_stat, 0, 0);
  if (stat == Start_g) {
    mvwprintw(win_stat, 1, 3, "START");
  } else if (stat == Pause_g) {
    mvwprintw(win_stat, 1, 3, "PAUSE");
  } else if (stat == Game_over_g) {
    mvwprintw(win_stat, 1, 1, "GAME OVER");
  } else if (stat == Win_g) {
    mvwprintw(win_stat, 1, 1, "YOU WIN");
  }
  wrefresh(win_stat);
}

static void render_params(const GameInfo_t* info, WINDOW* params_window) {
  werase(params_window);
  box(params_window, 0, 0);

  char score[10] = {0};
  sprintf(score, "%d", info->score);
  mvwprintw(params_window, 2, 4, "SCORE: ");
  mvwprintw(params_window, 2, 12, "%s", score);

  char high_score[10] = {0};
  sprintf(high_score, "%d", info->high_score);
  mvwprintw(params_window, 4, 4, "MAX SCORE: ");
  mvwprintw(params_window, 4, 16, "%s", high_score);

  char level[10] = {0};
  sprintf(level, "%d", info->level);
  mvwprintw(params_window, 6, 4, "LEVEL: ");
  mvwprintw(params_window, 6, 12, "%s", level);

  if (info->next) {
    mvwprintw(params_window, 8, 4, "NEXT:");
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        if (info->next[i][j] == 1) {
          mvwprintw(params_window, 9 + i, 4 + WIDTH_CELL * j, FILLER_CELL);
        }
      }
    }
  }

  wrefresh(params_window);
}
