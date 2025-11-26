#ifndef TESTING_H
#define TESTING_H

#include <check.h>
#include <unistd.h>

#include "../../brick_game/brick_game_back.h"
#include "../../brick_game/tetris/lib/tetris.h"

Suite *test_tetris(void);

#endif
