#include "snake.h"

s21::GameSnake& GetGameSnake() {
  static s21::GameSnake game{};
  return game;
}

extern "C" {
void userInput(UserAction_t action, bool hold) {
  s21::GameSnake& game = GetGameSnake();
  game.userInput(action, hold);
}

GameInfo_t updateCurrentState() {
  s21::GameSnake& game = GetGameSnake();
  return game.updateCurrentState();
}
}  // extern "C"