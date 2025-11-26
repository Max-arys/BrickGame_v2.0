#include "main_window.h"

#include <QApplication>
namespace s21 {
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) { setupUI(); }

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
  m_centralWidget = new QWidget(this);
  setCentralWidget(m_centralWidget);

  m_mainLayout = new QVBoxLayout(m_centralWidget);

  // Подпись выбора игры
  m_statusLabel = new QLabel("Select game with ← → and press Enter", this);
  m_statusLabel->setAlignment(Qt::AlignCenter);

  m_gameWidget = new GameWidget(this);
  // Подключить сигнал m_gameWidget к слоту главного окна
  connect(m_gameWidget, &GameWidget::gameStarted, this,
          &MainWindow::onGameStarted);

  m_mainLayout->addWidget(m_statusLabel);
  m_mainLayout->addWidget(m_gameWidget);

  // Название окна
  setWindowTitle("BrickGame");
  resize(400, 500);
}

void MainWindow::onGameStarted() {
  m_statusLabel->setText("Game running - Use arrow keys to play, ESC to exit");
}
}  // namespace s21
