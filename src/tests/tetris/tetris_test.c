#include "testing.h"

/**
 * @author GigaChat
 * @brief Этот файл содержит тесты для модуля Tetris, разработанного для
 * игры Brick Game. Тесты проверяют ключевые компоненты игры, включая
 * управление фигурами, начисление очков и проверку завершения игры.
 */

START_TEST(test_field_initialization) {
  GameInfo_t game_state = updateCurrentState();
  ck_assert_ptr_nonnull(game_state.field);  // Проверяем наличие поля
  ck_assert_int_eq(game_state.level, 1);  // Уровень изначально равен 1
  ck_assert_int_eq(game_state.score, 0);  // Начальные очки равны нулю
}
END_TEST

START_TEST(test_block_rotation) {
  Block_t* block = get_curr_block();
  block->block_type = I_figure;
  block->r_num = R0;

  rotate_tetromino();  // поворачиваем фигуру
  ck_assert_int_eq(block->r_num, R1);  // должна была сменить позицию вращения

  rotate_tetromino();                  // ещё раз поворачиваем
  ck_assert_int_eq(block->r_num, R2);  // опять смена положения
}
END_TEST

START_TEST(test_block_movement) {
  Block_t* block = get_curr_block();
  block->block_type = O_figure;
  block->coord_x = 5;
  block->coord_y = 5;

  move_block_left();  // сдвигаем фигуру влево
  ck_assert_int_eq(block->coord_x, 4);  // координата X должна уменьшиться

  move_block_right();                   // сдвигаем вправо
  ck_assert_int_eq(block->coord_x, 5);  // возвращаемся обратно
}
END_TEST

START_TEST(test_game_over_condition) {
  GameInfo_t* info = get_game_info();
  info->pause = Game_over_g;

  // После проигрыша игра должна сохранить максимальный счёт
  write_max_score();

  // Начинаем новую игру
  init_game();

  // Теперь статус игры должен вернуться к стартовому состоянию
  ck_assert_int_eq(info->pause, Start_g);
}
END_TEST

START_TEST(test_scoring_and_levels) {
  GameInfo_t* info = get_game_info();
  info->score = 800;  // добавляем достаточно очков для повышения уровня

  update_level();
  ck_assert_int_eq(info->level, 2);  // уровень должен повыситься

  // Очки для нового уровня должны уменьшить скорость игры
  ck_assert_int_lt(info->speed, SPEED);
}
END_TEST

START_TEST(test_attach_block) {
  // // Готовим начальное состояние
  userInput(Terminate, false);
  updateCurrentState();
  userInput(Start, false);
  updateCurrentState();
  int** field = get_game_field();

  // Полностью заполняем строку
  for (int x = 0; x < FIELD_W; ++x) {
    field[FIELD_H - 1][x] = 1;
  }

  Block_t* block = get_curr_block();
  Block_t old_block = *block;

  // Сдвигаем блок вних до тех пор пока он не будет прикреплен
  for (int i = 0; i < FIELD_H + 1; ++i) {
    if (old_block.block_type != block->block_type) break;
    userInput(Down, false);
    updateCurrentState();
    old_block.coord_y += 1;
  }

  GameInfo_t info = updateCurrentState();

  // Проверяем, что блок зафиксировался
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      ck_assert_int_eq(info.field[old_block.coord_y + i][old_block.coord_x + j],
                       old_block.block[i][j]);
    }
  }
}
END_TEST

START_TEST(test_consume_rows) {
  // Подготовим полное игровое поле с тремя строками
  userInput(Terminate, false);
  GameInfo_t info = updateCurrentState();
  info.score = 0;
  int** field = get_game_field();

  // Полностью заполняем последние 3 строки
  for (int y = 0; y < 3; ++y) {
    for (int x = 0; x < FIELD_W; ++x) {
      field[FIELD_H - 1 - y][x] = 1;
    }
  }

  // Другие клетки оставляем пустыми
  for (int y = 0; y < FIELD_H - 1 - 3; ++y) {
    for (int x = 0; x < FIELD_W; ++x) {
      field[y][x] = 0;
    }
  }

  // Удаляем полную строку
  consume_rows();
  info = updateCurrentState();

  // Проверьте удаление строки
  for (int x = 0; x < FIELD_W; ++x) {
    ck_assert_int_eq(field[FIELD_H - 1][x],
                     0);  // Полная строка должна исчезнуть
  }

  // Проверяем увеличение счёта
  ck_assert_int_eq(info.score, 700);
}
END_TEST

START_TEST(test_shift_block) {
  // Настраиваем игровой блок
  Block_t* block = get_curr_block();
  block->block_type = I_figure;
  block->r_num = R0;
  block->coord_y = FIELD_H - SIZE_BLOCK - 1;  // Рядом с нижней границей поля
  block->coord_x = FIELD_W / 2;

  // Двигаемся вниз
  shift_block();

  // Убедимся, что блок спустился на одну ячейку
  ck_assert_int_eq(block->coord_y, FIELD_H - SIZE_BLOCK);
}
END_TEST

START_TEST(test_auto_shift_block) {
  userInput(Terminate, false);
  updateCurrentState();
  userInput(Start, false);
  updateCurrentState();

  Block_t* block = get_curr_block();
  // проверяем позицию блока на старте
  ck_assert_int_eq(block->coord_y, START_BLOCK_Y);
  ck_assert_int_eq(block->coord_x, START_BLOCK_X);

  // При следующем обновлении состояния если таймер истек, блок сдвинется вниз
  sleep(1);
  updateCurrentState();
  ck_assert_int_eq(block->coord_y, START_BLOCK_Y + 1);
  ck_assert_int_eq(block->coord_x, START_BLOCK_X);
}
END_TEST

START_TEST(test_userInput_status) {
  // Настроим начальное состояние
  userInput(Terminate, false);
  GameInfo_t info = updateCurrentState();

  // Отправляем команду старта игры
  userInput(Start, false);
  info = updateCurrentState();
  ck_assert_int_eq(info.pause, Active_g);  // Игра должна начать играть

  // Пауза игры
  userInput(Pause, false);
  info = updateCurrentState();
  ck_assert_int_eq(info.pause, Pause_g);  // Игра должна перейти в паузу

  // Продолжаем игру
  userInput(Pause, false);
  info = updateCurrentState();
  ck_assert_int_eq(info.pause, Active_g);  // Игра возобновляется

  // Завершаем игру
  userInput(Terminate, false);
  info = updateCurrentState();
  ck_assert_int_eq(info.pause, Start_g);  // Игра должна перезагрузиться
}
END_TEST

START_TEST(test_userInput_move) {
  // Настроим начальное состояние
  userInput(Terminate, false);
  GameInfo_t info = updateCurrentState();

  // Отправляем команду старта игры
  userInput(Start, false);
  info = updateCurrentState();
  ck_assert_int_eq(info.pause, Active_g);  // Игра должна начать играть

  // Движение влево
  Block_t* block = get_curr_block();
  int old_y = block->coord_y;
  int old_x = block->coord_x;
  userInput(Left, false);
  updateCurrentState();
  int new_y = block->coord_y;
  int new_x = block->coord_x;
  ck_assert_int_eq(old_y, new_y);
  ck_assert_int_eq(old_x - 1, new_x);

  // Движение вправо
  old_x = new_x;
  userInput(Right, false);
  updateCurrentState();
  new_y = block->coord_y;
  new_x = block->coord_x;
  ck_assert_int_eq(old_y, new_y);
  ck_assert_int_eq(old_x + 1, new_x);

  // Движение вниз
  old_x = new_x;
  userInput(Down, false);
  updateCurrentState();
  new_y = block->coord_y;
  new_x = block->coord_x;
  ck_assert_int_eq(old_y + 1, new_y);
  ck_assert_int_eq(old_x, new_x);

  // Поворот
  Figure old_block_type = block->block_type;
  Rotate_num old_r_num = block->r_num;
  userInput(Action, false);
  updateCurrentState();

  ck_assert_int_eq(old_block_type, block->block_type);
  ck_assert_int_eq((old_r_num + 1) % 4, block->r_num);
  const char** new_block = get_figure(old_block_type, (old_r_num + 1) % 4);
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      ck_assert_int_eq(new_block[i][j], block->block[i][j]);
    }
  }
}
END_TEST

START_TEST(test_handle_user_input) {
  // Настроим начальное состояние
  GameInfo_t* info = get_game_info();
  int* action = get_curr_action();

  // Переводим игру в активное состояние
  *action = Start;
  handle_user_input(action, info);
  ck_assert_int_eq(info->pause, Active_g);  // Игра должна начинаться

  // Ставим игру на паузу
  *action = Pause;
  handle_user_input(action, info);
  ck_assert_int_eq(info->pause, Pause_g);  // Игра должна приостановиться

  // Возобновляем игру
  *action = Pause;
  handle_user_input(action, info);
  ck_assert_int_eq(info->pause, Active_g);  // Игра должна возобновляться

  // Проверяем завершение игры
  *action = Terminate;
  handle_user_input(action, info);
  ck_assert_int_eq(info->pause, Start_g);  // Игра должна быть перезапущена
}
END_TEST

START_TEST(test_start_game) {
  // Настроим начальное состояние
  GameInfo_t* info = get_game_info();
  info->pause = Start_g;

  // Начинаем игру
  start_game();
  ck_assert_int_eq(info->pause, Active_g);  // Игра должна начать играть
}
END_TEST

START_TEST(test_terminate_game) {
  // Настроим начальное состояние
  GameInfo_t* info = get_game_info();
  info->pause = Active_g;

  // Завершаем игру
  terminate_game();
  ck_assert_int_eq(info->pause,
                   Start_g);  // Игра должна завершиться и подготовиться заново
}
END_TEST

START_TEST(test_get_figure) {
  // Массивы фигур и направлений поворота
  Figure figures[] = {I_figure, O_figure, S_figure, Z_figure,
                      T_figure, L_figure, J_figure};
  Rotate_num rotations[] = {R0, R1, R2, R3};

  size_t num_figures = sizeof(figures) / sizeof(figures[0]);
  size_t num_rotations = sizeof(rotations) / sizeof(rotations[0]);

  // Проходим по каждому типу фигуры и направлению поворота
  for (size_t i = 0; i < num_figures; ++i) {
    for (size_t j = 0; j < num_rotations; ++j) {
      const char** res = get_figure(figures[i], rotations[j]);
      ck_assert_ptr_nonnull(res);  // Вернувшаяся фигура не должна быть пустой
    }
  }
}
END_TEST

Suite* test_tetris() {
  Suite* suite = suite_create("Tetris Tests");
  TCase* core_case = tcase_create("Core Functionality");

  tcase_add_test(core_case, test_field_initialization);
  tcase_add_test(core_case, test_block_rotation);
  tcase_add_test(core_case, test_block_movement);
  tcase_add_test(core_case, test_game_over_condition);
  tcase_add_test(core_case, test_scoring_and_levels);
  tcase_add_test(core_case, test_attach_block);
  tcase_add_test(core_case, test_consume_rows);
  tcase_add_test(core_case, test_shift_block);
  tcase_add_test(core_case, test_auto_shift_block);
  tcase_add_test(core_case, test_userInput_status);
  tcase_add_test(core_case, test_userInput_move);
  tcase_add_test(core_case, test_handle_user_input);
  tcase_add_test(core_case, test_start_game);
  tcase_add_test(core_case, test_terminate_game);
  tcase_add_test(core_case, test_get_figure);

  suite_add_tcase(suite, core_case);
  return suite;
}
