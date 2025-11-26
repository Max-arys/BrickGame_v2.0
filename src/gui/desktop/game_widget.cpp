#include "game_widget.h"

#include <QDebug>
#include <QKeyEvent>
#include <QPainter>

namespace s21 {
GameWidget::GameWidget(QWidget* parent)
    : QWidget(parent),
      m_gameController(&m_gameLoader),
      m_currentState(GameSelection),
      m_currentGameIndex(0) {
  setFixedSize(400, 500);

  // Установка политики фокуса, когда объект сможет принимать пользовательский
  // ввод
  setFocusPolicy(Qt::StrongFocus);

  m_availableGames << TETRIS_LIB << SNSKE_LIB;
  m_gameNames << "Tetris" << "Snake";

  connect(&m_gameTimer, &QTimer::timeout, this, &GameWidget::gameUpdate);
}

GameWidget::~GameWidget() {}

void GameWidget::startGame() {
  if (m_gameLoader.loadGame(m_availableGames[m_currentGameIndex])) {
    m_currentState = GameRunn;
    m_gameTimer.start(DELAY_UPDATE);
    emit gameStarted();  // Испускаем сигнал
    update();  // Запускает цепочку событий, ведущую к вызову paintEvent()
  }
}

void GameWidget::pauseGame() {
  if (m_currentState == GameRunn && info.pause == Active_g) {
    m_gameTimer.stop();
  } else if (m_currentState == GameRunn && info.pause == Pause_g) {
    m_gameTimer.start(DELAY_UPDATE);
  }
  update();
}

/**
 * @brief Приостанавливает игру на заданное в DELAY_STOP время, для создания
 * паузы перед загрузкой новой игры.
 */
void GameWidget::delayGame() {
  m_gameTimer.stop();

  // Временный таймер, после истечения заданного времени выполнит действие и
  // удалится
  QTimer::singleShot(DELAY_STOP, this, [this]() {
    m_gameTimer.start(DELAY_UPDATE);
    update();
  });
}

void GameWidget::showGameSelection() {
  m_gameTimer.stop();
  m_gameLoader.unloadGame();
  m_currentState = GameSelection;
  update();
}

/**
 * @brief Обрабатывает событие перерисовки виджета
 * Этот метод отвечает за отрисовку графического содержимого виджета.
 * Он вызывается автоматически при необходимости обновления отображения.
 * @param event указатель на событие перерисовки
 * @note Метод вызывается асинхронно после вызовов update() или repaint()
 */
void GameWidget::paintEvent(QPaintEvent* event) {
  Q_UNUSED(event);

  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);

  painter.fillRect(rect(), QColor(45, 45, 45));

  if (m_currentState == GameSelection) {
    renderGameSelection();
  } else {
    renderGame();
  }
}

void GameWidget::keyPressEvent(QKeyEvent* event) {
  if (m_currentState == GameSelection) {
    processSelectionInput(event->key());
  } else {
    if (event->key() == Qt::Key_Escape) {
      showGameSelection();
    } else {
      m_gameController.processGameInput(event->key());
    }
  }
}

void GameWidget::gameUpdate() {
  if (m_currentState == GameRunn) {
    update();
  }
}

void GameWidget::renderGame() {
  if (!m_gameLoader.isLoaded()) return;

  info = m_gameController.updateCurrentState();
  QPainter painter(this);

  int cellSize = 25;
  int fieldX = 0;
  int fieldY = 0;
  int fieldWidth = FIELD_W * cellSize;
  int fieldHeight = FIELD_H * cellSize;

  // Заливаем поле серым цветом
  painter.fillRect(fieldX - 1, fieldY - 1, fieldWidth + 2, fieldHeight + 2,
                   FIELD_BACKGROUND);

  // Рисуем еле видную сетку
  painter.setPen(QPen(GRID_COLOR, 1));

  // Вертикальные линии сетки
  for (int x = 0; x <= FIELD_W; x++) {
    int lineX = fieldX + x * cellSize;
    painter.drawLine(lineX, fieldY, lineX, fieldY + fieldHeight);
  }

  // Горизонтальные линии сетки
  for (int y = 0; y <= FIELD_H; y++) {
    int lineY = fieldY + y * cellSize;
    painter.drawLine(fieldX, lineY, fieldX + fieldWidth, lineY);
  }

  // Отрисовка заполненных ячеек
  for (int i = 0; i < FIELD_H; ++i) {
    for (int j = 0; j < FIELD_W; ++j) {
      if (info.field && info.field[i][j] == 1) {
        painter.fillRect(fieldX + j * cellSize, fieldY + i * cellSize,
                         cellSize - 1, cellSize - 1, CELL_COLOR);
      }
    }
  }

  // Отрисовка следующей фигуры
  if (info.next) {
    painter.setPen(Qt::white);
    painter.drawText(fieldWidth + 5, 50, "Next:");
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        if (info.next[i][j] == 1) {
          painter.fillRect(fieldWidth + 5 + j * cellSize, 30 + i * cellSize,
                           cellSize - 1, cellSize - 1, CELL_COLOR);
        }
      }
    }
  }

  painter.setPen(Qt::white);
  painter.drawText(fieldWidth + 5, 150, QString("Score: %1").arg(info.score));
  painter.drawText(fieldWidth + 5, 170,
                   QString("High Score: %1").arg(info.high_score));
  painter.drawText(fieldWidth + 5, 190, QString("Level: %1").arg(info.level));

  if (info.pause == Pause_g) {
    painter.drawText(fieldWidth / 2, fieldHeight / 3, "PAUSE");
    pauseGame();
  }

  if (info.pause == Start_g) {
    painter.drawText(fieldWidth / 2, fieldHeight / 3, "START");
  }

  if (info.pause == Game_over_g) {
    // Очищаем поле
    painter.fillRect(fieldX - 1, fieldY - 1, fieldWidth + 2, fieldHeight + 2,
                     FIELD_BACKGROUND);
    painter.drawText(fieldWidth / 2 - 20, fieldHeight / 3, "GAME OVER");
    delayGame();
  }

  if (info.pause == Win_g) {
    painter.fillRect(fieldX - 1, fieldY - 1, fieldWidth + 2, fieldHeight + 2,
                     FIELD_BACKGROUND);
    painter.drawText(fieldWidth / 2, fieldHeight / 3, "YOU WIN");
    delayGame();
  }
}

void GameWidget::renderGameSelection() {
  QPainter painter(this);
  painter.setPen(Qt::white);

  QString gameName = m_gameNames[m_currentGameIndex];
  QFont font = painter.font();
  font.setPointSize(20);
  painter.setFont(font);
  painter.drawText(rect(), Qt::AlignCenter, gameName);

  font.setPointSize(10);
  painter.setFont(font);
  painter.drawText(rect().adjusted(0, 100, 0, 0), Qt::AlignCenter,
                   "Use ← → to select game\nPress Enter to begin");
}

/**
 * @brief Обрабатывает ввод с клавиатуры для навигации по списку игр
 * Метод обрабатывает нажатия клавиш для выбора игры в меню. Поддерживаются
 * клавиши со стрелками для навигации и клавиши Enter для запуска выбранной
 * игры.
 * @param key код нажатой клавиши
 */
void GameWidget::processSelectionInput(int key) {
  switch (key) {
    case Qt::Key_Left:
      m_currentGameIndex = (m_currentGameIndex - 1 + m_availableGames.size()) %
                           m_availableGames.size();
      update();
      break;
    case Qt::Key_Right:
      m_currentGameIndex = (m_currentGameIndex + 1) % m_availableGames.size();
      update();
      break;
    case Qt::Key_Return:  // Backspace
    case Qt::Key_Enter:
      startGame();
      break;
  }
}
}  // namespace s21
