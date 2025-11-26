#include "snake.h"

namespace s21 {

// ==================== APPLE CLASS ====================

const std::pair<int, int>& Apple::getPoint() { return point; }

void Apple::spawn(const Snake& snake) {
  bool point_is_valid;

  do {
    point_is_valid = true;
    point.first = std::rand() % FIELD_H;
    point.second = std::rand() % FIELD_W;

    for (const auto& segment : snake.getBody()) {
      if (segment.first == point.first && segment.second == point.second) {
        point_is_valid = false;
        break;
      }
    }
  } while (!point_is_valid);
}

void Apple::setPoint(int y, int x) {
  point.first = y;
  point.second = x;
}

// ==================== SNAKE CLASS ====================

const std::vector<std::pair<int, int>>& Snake::getBody() const { return body; }

void Snake::cutTail() { body.pop_back(); }

void Snake::spawn() {
  curr_direct = DUp;
  new_direct = DUp;
  body.resize(SNAKE_MIN_SIZE);
  for (int i = 0; i < SNAKE_MIN_SIZE; ++i) {
    body[i] = {8 + i, 5};
  }
}

bool Snake::setDirection(int direct) {
  bool is_set{true};
  switch (direct) {
    case Left:
      new_direct = DLeft;
      break;
    case Right:
      new_direct = DRight;
      break;
    case Up:
      new_direct = DUp;
      break;
    case Down:
      new_direct = DDown;
      break;
    default:
      new_direct = DAhead;
      break;
  }

  if (new_direct == DAhead || isOppositeDirection(curr_direct, new_direct)) {
    new_direct = curr_direct;
    is_set = false;
  }
  return is_set;
}

void Snake::move() {
  auto head = body.front();
  auto new_head = head;
  calcNewHead(new_head);
  body.insert(body.begin(), new_head);
  curr_direct = new_direct;
}

void Snake::calcNewHead(std::pair<int, int>& new_head) {
  switch (new_direct) {
    case DLeft:
      new_head.second--;
      break;
    case DRight:
      new_head.second++;
      break;
    case DUp:
      new_head.first--;
      break;
    case DDown:
      new_head.first++;
      break;
    case DAhead:
      break;
  }
}

bool Snake::isOppositeDirection(Direction a, Direction b) {
  return (a == DLeft && b == DRight) || (a == DRight && b == DLeft) ||
         (a == DUp && b == DDown) || (a == DDown && b == DUp);
}

// ==================== GAME SNAKE CLASS ====================

GameSnake::GameSnake() {
  for (int i = 0; i < FIELD_H; ++i) {
    field_ptrs[i] = field[i];
  }

  game_info.field = field_ptrs;
  game_info.next = nullptr;
}

void GameSnake::userInput(UserAction_t action, bool hold) {
  (void)hold;
  if (action >= Start && action <= Action) curr_action = action;
}

GameInfo_t GameSnake::updateCurrentState() {
  if (!initialized) {
    srand(time(NULL));
    init_game();
    last_move = currentTimeMillis();
    updateRenderField();
    initialized = true;
  }

  handleUserInput();

  // Движение по таймеру
  if (game_info.pause == Active_g) {
    unsigned long long current_time = currentTimeMillis();
    if (current_time - last_move >= (unsigned long long)game_info.speed) {
      moveSnake();
      if (game_info.pause == Active_g) updateRenderField();
      last_move = current_time;
    }
  }

  curr_action = NOT_ACTION;

  return game_info;
}

void GameSnake::updateRenderField() {
  clear_field();
  auto point = apple.getPoint();
  field[point.first][point.second] = 1;

  for (auto point : snake.getBody()) {
    field[point.first][point.second] = 1;
  }
}

void GameSnake::clear_field() {
  for (auto& row : field) {
    for (auto& cell : row) {
      cell = 0;
    }
  }
}

unsigned long long GameSnake::currentTimeMillis() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (unsigned long long)(tv.tv_sec) * 1000 +
         (unsigned long long)(tv.tv_usec) / 1000;
}

void GameSnake::handleUserInput() {
  if ((game_info.pause == Start_g) && (curr_action == Start)) {
    game_info.pause = Active_g;
  } else if ((curr_action == Pause) && (game_info.pause == Active_g)) {
    game_info.pause = Pause_g;
  } else if ((curr_action == Pause) && (game_info.pause == Pause_g)) {
    game_info.pause = Active_g;
  } else if ((curr_action == Left || curr_action == Right ||
              curr_action == Up || curr_action == Down) &&
             (game_info.pause == Active_g)) {
    if (snake.setDirection(curr_action)) {
      moveSnake();
      if (game_info.pause == Active_g) {
        updateRenderField();
        last_move = currentTimeMillis();
      }
    }
  } else if ((curr_action == Action) && (game_info.pause == Active_g)) {
    moveSnake();
    if (game_info.pause == Active_g) {
      updateRenderField();
      last_move = currentTimeMillis();
    }

  } else if (curr_action == Terminate) {
    restart();
  } else if (game_info.pause == Game_over_g) {
    restart();
  } else if (game_info.pause == Win_g) {
    restart();
  }
}

void GameSnake::restart() {
  write_max_score();
  init_game();
  updateRenderField();
}

void GameSnake::init_game() {
  snake.spawn();
  apple.spawn(snake);

  game_info.high_score = read_max_score();
  game_info.score = 0;
  game_info.level = 1;
  game_info.speed = SPEED;
  game_info.pause = Start_g;
}

void GameSnake::moveSnake() {
  snake.move();

  if (isCollision()) {
    game_info.pause = Game_over_g;
  } else {
    if (isSnakeEat()) {
      apple.spawn(snake);
      ++game_info.score;
      update_level();
      if (game_info.score > game_info.high_score) {
        game_info.high_score = game_info.score;
      }
      if (game_info.score == WIN_SCORE) game_info.pause = Win_g;
    } else {
      snake.cutTail();
    }
  }
}

void GameSnake::update_level() {
  int new_level = game_info.score / NEW_LEVEL_TRESHOLD + 1;
  if (new_level > MAX_LEVEL) {
    new_level = MAX_LEVEL;
  }
  game_info.speed -= (new_level - game_info.level) * SPEED_STEP;
  game_info.level = new_level;
}

bool GameSnake::isSnakeEat() {
  const auto& head = snake.getBody()[0];
  const auto& apple_point = apple.getPoint();
  return (head.first == apple_point.first && head.second == apple_point.second);
}

bool GameSnake::isCollision() {
  const auto& body = snake.getBody();
  const auto& head = body[0];

  if (head.first < 0 || head.first >= FIELD_H || head.second < 0 ||
      head.second >= FIELD_W) {
    return true;
  }

  // Проверка столкновения головы с телом
  return std::any_of(
      body.begin() + 1, body.end(), [&head](const auto& segment) {
        return segment.first == head.first && segment.second == head.second;
      });
}

/**
 * @brief Чтение максимального счета игры из файла, если файла нет то он бедет
 * создан.
 * @return Максимальный счет
 */
int GameSnake::read_max_score() {
  int high_score = 0;
  std::ifstream file(SCORE_FILE, std::ios::binary);
  if (file) {
    file.read((char*)&high_score, sizeof(int));
    if (!file) high_score = 0;
  }
  return high_score;
}

/**
 * @brief Запись максимального счета. Если текущий счет больше счета в файле,
 * в файл будет записан текущий счет.
 */
void GameSnake::write_max_score() {
  if (game_info.score >= game_info.high_score) {
    std::ofstream file(SCORE_FILE, std::ios::binary);
    if (file) {
      file.write((char*)(&game_info.score), sizeof(int));
    }
  }
}

}  // namespace s21
