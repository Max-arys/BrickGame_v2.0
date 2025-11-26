#ifndef GAME_LOADER_H
#define GAME_LOADER_H

#include <QLibrary>  // Загрузка динамических библиотек
#include <QObject>

#include "../../brick_game/brick_game_back.h"

namespace s21 {
class GameLoader : public QObject {
  Q_OBJECT

 public:
  explicit GameLoader(QObject* parent = nullptr);
  ~GameLoader();

  bool loadGame(const QString& libraryPath);
  void unloadGame();

  void userInput(UserAction_t action, bool hold);
  GameInfo_t updateCurrentState();

  bool isLoaded() const { return m_loaded; }

 private:
  QLibrary* m_library;
  bool m_loaded;

  void (*m_userInput)(UserAction_t, bool);
  GameInfo_t (*m_updateCurrentState)();
};
}  // namespace s21
#endif  // GAME_LOADER_H
