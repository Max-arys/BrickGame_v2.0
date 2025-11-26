#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "game_loader.h"

namespace s21 {
class GameController {
 private:
  GameLoader* m_gameLoader;

 public:
  explicit GameController(GameLoader* game_loader = nullptr);
  ~GameController();

  void processGameInput(int key);
  GameInfo_t updateCurrentState();
};
}  // namespace s21
#endif  // GAMECONTROLLER_H
