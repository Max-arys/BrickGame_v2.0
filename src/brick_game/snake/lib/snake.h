#ifndef SNAKE_H
#define SNAKE_H

#include <sys/time.h>  // для gettimeofday

#include <algorithm>  // для std::any_of
#include <fstream>    // для работы с файлами
#include <utility>    // для std::pair
#include <vector>

#include "../../brick_game_back.h"

namespace s21 {

#define SCORE_FILE "snake_max_score.txt"
// Количество очков для получения следующего уровня
#define NEW_LEVEL_TRESHOLD 5
#define MAX_LEVEL 10
#define SNAKE_MIN_SIZE 4
#define WIN_SCORE (200 - SNAKE_MIN_SIZE)

#define SPEED 450  // Время задержки в милисекундах
#define SPEED_STEP 50
#define NOT_ACTION -21

enum Direction { DLeft, DRight, DUp, DDown, DAhead };

class Snake {
 private:
  std::vector<std::pair<int, int>> body{};
  Direction curr_direct{DUp};
  Direction new_direct{DUp};

 public:
  void spawn();
  bool setDirection(int direct);
  void move();
  void cutTail();
  const std::vector<std::pair<int, int>>& getBody() const;

 private:
  void calcNewHead(std::pair<int, int>& new_head);
  bool isOppositeDirection(Direction a, Direction b);
};  // class Snake

class Apple {
 private:
  std::pair<int, int> point{};

 public:
  const std::pair<int, int>& getPoint();
  void spawn(const Snake& snake);
  void setPoint(int y, int x);
};  // class Apple

class GameSnake {
 private:
  int field[FIELD_H][FIELD_W]{};
  int* field_ptrs[FIELD_H]{};
  Snake snake{};

  GameInfo_t game_info{};
  int curr_action{NOT_ACTION};
  bool initialized{false};
  unsigned long long last_move{};

 protected:
  Apple apple{};

 public:
  GameSnake();
  void userInput(UserAction_t action, bool hold);
  GameInfo_t updateCurrentState();

 private:
  void updateRenderField();
  void clear_field();
  unsigned long long currentTimeMillis();
  void handleUserInput();
  void moveSnake();
  bool isCollision();
  bool isSnakeEat();
  void restart();
  void init_game();
  void update_level();
  int read_max_score();
  void write_max_score();
};  // class GameSnake
}  // namespace s21

#endif
