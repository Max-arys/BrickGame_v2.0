#include "testing.h"

class TestGameSnake : public s21::GameSnake {
 public:
  using s21::GameSnake::apple;
};

TEST(SnakeTest, ConnectorUpdateCurrentState) {
  GameInfo_t info = updateCurrentState();
  EXPECT_NE(info.field, nullptr);
  EXPECT_EQ(info.next, nullptr);
  EXPECT_EQ(info.score, 0);
  EXPECT_EQ(info.high_score, 0);
  EXPECT_EQ(info.level, 1);
  EXPECT_EQ(info.pause, Start_g);
}

TEST(SnakeTest, ConnectorInput) {
  GameInfo_t info = updateCurrentState();
  userInput(Start, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Active_g);
}

TEST(SnakeTest, StatusGame) {
  s21::GameSnake game{};
  GameInfo_t info = game.updateCurrentState();
  userInput(Start, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Active_g);
  userInput(Pause, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Pause_g);
  userInput(Pause, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Active_g);
  userInput(Terminate, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Start_g);
  userInput(Start, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Active_g);
  // Столкновение
  userInput(Up, false);
  updateCurrentState();
  userInput(Left, false);
  updateCurrentState();
  userInput(Down, false);
  updateCurrentState();
  userInput(Right, false);
  info = updateCurrentState();
  EXPECT_EQ(info.pause, Game_over_g);
}

TEST(SnakeTest, OppositeDirection) {
  s21::GameSnake game{};
  GameInfo_t info = game.updateCurrentState();
  game.userInput(Start, false);
  info = game.updateCurrentState();
  EXPECT_EQ(info.pause, Active_g);
  game.userInput(Down, false);
  info = game.updateCurrentState();
  game.userInput(Action, false);
  info = game.updateCurrentState();
  // Сохраняется движение вверх

  EXPECT_EQ(info.field[7][5], 1);
  EXPECT_EQ(info.field[8][5], 1);
  EXPECT_EQ(info.field[9][5], 1);
  EXPECT_EQ(info.field[10][5], 1);
}

TEST(SnakeTest, AutoMove) {
  s21::GameSnake game{};
  GameInfo_t info = game.updateCurrentState();
  game.userInput(Start, false);
  info = game.updateCurrentState();
  EXPECT_EQ(info.pause, Active_g);
  game.userInput(Down, false);
  game.updateCurrentState();
  std::this_thread::sleep_for(std::chrono::milliseconds(info.speed + 1));
  info = game.updateCurrentState();
  // Сохраняется движение вверх
  EXPECT_EQ(info.field[7][5], 1);
  EXPECT_EQ(info.field[8][5], 1);
  EXPECT_EQ(info.field[9][5], 1);
  EXPECT_EQ(info.field[10][5], 1);
}

TEST(SnakeTest, UpdateLevelScore) {
  TestGameSnake game{};
  GameInfo_t info = game.updateCurrentState();
  game.userInput(Start, false);
  info = game.updateCurrentState();
  game.apple.setPoint(7, 5);
  game.userInput(Action, false);
  info = game.updateCurrentState();
  EXPECT_EQ(info.score, 1);
  EXPECT_EQ(info.high_score, 1);
  EXPECT_EQ(info.level, 1);
  for (int i = 6; i > 2; --i) {
    game.apple.setPoint(i, 5);
    game.userInput(Action, false);
    info = game.updateCurrentState();
  }
  EXPECT_EQ(info.score, 5);
  EXPECT_EQ(info.high_score, 5);
  EXPECT_EQ(info.level, 2);
}