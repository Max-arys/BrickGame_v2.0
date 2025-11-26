/*
 * 1. userInput(UserAction_t action, bool hold) - передача пользовательского
 * ввода в игру
 *    - Функция только сохраняет действие, но не изменяет игровое состояние
 *
 * 2. updateCurrentState() - обновление и получение текущего состояния игры
 *    - Функция обновляет внутреннее состояние игры
 *    - Возвращает актуальное состояние игры (GameInfo_t)
 *
 * Обновление состояния игры происходит только при вызове updateCurrentState().
 */

#ifndef BRICK_GAME_BACK_H
#define BRICK_GAME_BACK_H

#include <stdbool.h>

#define FIELD_H 20
#define FIELD_W 10

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef enum {
  Start_g,
  Pause_g,
  Active_g,
  Active_fast_g,
  Win_g,
  Game_over_g
} StatusGame_t;

typedef struct {
  int** field;
  int** next;
  int score;
  int high_score;
  int level;
  int speed;  // Скорость игры в милисекундах
  int pause;  // Статус игры.
} GameInfo_t;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Передает действия пользователя игре изменяя состояние игры, если
 * действий не было применяется действие по умолчанию
 */
void userInput(UserAction_t action, bool hold);

/**
 * @brief Получает актуальное состояние игры
 */
GameInfo_t updateCurrentState();

#ifdef __cplusplus
}
#endif

#endif  // BRICK_GAME_BACK_H
