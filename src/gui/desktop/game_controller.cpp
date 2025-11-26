#include "game_controller.h"

namespace s21 {
GameController::GameController(GameLoader* game_loader)
    : m_gameLoader{game_loader} {};

GameController::~GameController() {};

void GameController::processGameInput(int key) {
  switch (key) {
    case Qt::Key_Left:
      m_gameLoader->userInput(Left, false);
      break;
    case Qt::Key_Right:
      m_gameLoader->userInput(Right, false);
      break;
    case Qt::Key_Up:
      m_gameLoader->userInput(Up, false);
      break;
    case Qt::Key_Down:
      m_gameLoader->userInput(Down, false);
      break;
    case Qt::Key_Space:
      m_gameLoader->userInput(Action, false);
      break;
    case Qt::Key_P:
      m_gameLoader->userInput(Pause, false);
      break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
      m_gameLoader->userInput(Start, false);
      break;
  }
}

GameInfo_t GameController::updateCurrentState() {
  return m_gameLoader->updateCurrentState();
}
}  // namespace s21
