#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QHBoxLayout>  // Горизонтальный макет для размещения виджетов.
#include <QLabel>  // Виджет для отображения текста или изображений
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>  // Вертикальный макет для размещения виджетов.

#include "game_widget.h"

namespace s21 {
class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  MainWindow(QWidget* parent = nullptr);
  ~MainWindow();

 private slots:
  void onGameStarted();

 private:
  void setupUI();

  GameWidget* m_gameWidget;
  QWidget* m_centralWidget;
  QVBoxLayout* m_mainLayout;
  QLabel* m_gameTitleLabel;
  QLabel* m_statusLabel;
};
}  // namespace s21
#endif  // MAIN_WINDOW_H
