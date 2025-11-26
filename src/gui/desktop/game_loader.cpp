#include "game_loader.h"

#include <QDebug>

namespace s21 {
GameLoader::GameLoader(QObject* parent)
    : QObject(parent),
      m_library(nullptr),
      m_loaded(false),
      m_userInput(nullptr),
      m_updateCurrentState(nullptr) {}

GameLoader::~GameLoader() { unloadGame(); }

bool GameLoader::loadGame(const QString& libraryPath) {
  unloadGame();

  m_library = new QLibrary(libraryPath);

  if (!m_library->load()) {
    qDebug() << "Failed to load library:" << m_library->errorString();
    delete m_library;
    m_library = nullptr;
    return false;
  }

  m_userInput = (void (*)(UserAction_t, bool))m_library->resolve("userInput");
  m_updateCurrentState =
      (GameInfo_t(*)())m_library->resolve("updateCurrentState");

  if (!m_userInput || !m_updateCurrentState) {
    qDebug() << "Failed to resolve functions";
    unloadGame();
    return false;
  }

  m_loaded = true;
  return true;
}

void GameLoader::unloadGame() {
  if (m_library) {
    m_library->unload();
    delete m_library;
    m_library = nullptr;
  }

  m_loaded = false;
  m_userInput = nullptr;
  m_updateCurrentState = nullptr;
}

void GameLoader::userInput(UserAction_t action, bool hold) {
  if (m_loaded && m_userInput) {
    m_userInput(action, hold);
  }
}

GameInfo_t GameLoader::updateCurrentState() {
  if (m_loaded && m_updateCurrentState) {
    return m_updateCurrentState();
  }

  GameInfo_t emptyState = {0};
  return emptyState;
}
}  // namespace s21
