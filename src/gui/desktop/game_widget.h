#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QKeyEvent>  // Класс для обработки событий нажатия клавиш клавиатуры.
#include <QPaintEvent>  //  Класс, который используется для обработки событий перерисовки виджета.
#include <QTimer>
#include <QWidget>

#include "game_controller.h"
#include "game_loader.h"

#define TETRIS_LIB "./libtetris.so"
#define SNSKE_LIB "./libsnake.so"
#define DELAY_UPDATE 16  // ~60 FPS
#define DELAY_STOP 2000  // время демонстрации надписи проигрыша или победы

namespace s21 {
class GameWidget : public QWidget {
  Q_OBJECT

 public:
  explicit GameWidget(QWidget* parent = nullptr);
  ~GameWidget();

 signals:
  void gameStarted();

 public slots:
  void startGame();
  void pauseGame();
  void delayGame();
  void showGameSelection();

 protected:
  void paintEvent(QPaintEvent* event) override;
  void keyPressEvent(QKeyEvent* event) override;

 private slots:
  void gameUpdate();

 private:
  // Цвета для оформления
  const QColor FIELD_BACKGROUND = QColor(40, 40, 40);
  const QColor GRID_COLOR = QColor(80, 80, 80);
  const QColor NEXT_BACKGROUND = QColor(30, 30, 30);
  const QColor CELL_COLOR = Qt::green;

  void renderGame();
  void renderGameSelection();
  void processSelectionInput(int key);

  enum AppState { GameSelection, GameRunn };

  GameLoader m_gameLoader;
  GameController m_gameController;
  QTimer m_gameTimer;

  AppState m_currentState;
  GameInfo_t info;

  int m_currentGameIndex;
  QStringList m_availableGames;
  QStringList m_gameNames;
};
}  // namespace s21
#endif  // GAME_WIDGET_H
