#include "testing.h"

int main() {
  int failed = 0;
  Suite *s21_tetris_test[] = {test_tetris(), NULL};

  for (int i = 0; s21_tetris_test[i] != NULL; i++) {
    SRunner *sr = srunner_create(s21_tetris_test[i]);

    // CK_NOFORK все тесты в одном процессе
    srunner_set_fork_status(sr, CK_NOFORK);
    srunner_run_all(sr, CK_NORMAL);

    failed += srunner_ntests_failed(sr);
    srunner_free(sr);
  }
  const char *fail = "\033[1;91m FAILED";
  const char *great = "\033[1;32m GREAT";
  printf("=========%s \033[0m: %d =========\n", failed ? fail : great, failed);

  return failed == 0 ? 0 : 1;
}
