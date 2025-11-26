#include "cli.h"

int main(void) {
  init_ncurses();
  int key = 1;
  while (key != ESC) {
    show_main_enu();
    key = getch();
    if (key == '1') {
      game_loop(TETRIS_LIB);
    } else if (key == '2') {
      game_loop(SNAKE_LIB);
    }
  }
  endwin();
  return 0;
}