#ifndef CLI_H
#define CLI_H

#include <dlfcn.h>  // Работа с динамическии библиотеками
#include <ncurses.h>

#include "../../brick_game/brick_game_back.h"

#define ACTION_BUTTON ' ' /*space bar key*/
#define ESC 27            /*Esc key*/
#define PAUSE_BUTTON 'p'  /*p key*/
#define START_BUTTON1 's' /*Enter key*/
#define START_BUTTON2 10  /*Enter key*/

#define GAME_DELAY 16  // милисекунд

#define TETRIS_LIB "./libtetris.so"
#define SNAKE_LIB "./libsnake.so"

#define STOP_LOOP -21

// Параметр WIDTH_CELL должен соответствовать ширине FILLER_CELL
#define FILLER_CELL "[]"
#define WIDTH_CELL 2

typedef void (*userInput_t)(UserAction_t, bool);
typedef GameInfo_t (*updateCurrentState_t)();

// Структура для хранения загруженной игры и ее функций
typedef struct {
  void* library_handle;
  userInput_t userInput;
  updateCurrentState_t updateCurrentState;
} GameInterface_t;

void init_ncurses(void);
void show_main_enu();
void game_loop(const char* lib_name);

#endif
