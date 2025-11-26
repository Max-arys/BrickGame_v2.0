GAME = tetris
LIB = lib$(GAME).so

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
OPT_FLAG = -O2
LIB_OBJ_FLAGS = $(CFLAGS) -fPIC
LIB_FLAGS = $(CFLAGS) -shared

GCOV_FLAGS = --coverage
CHECK_FLAGS = -lcheck -lsubunit -lm

BUILD_DIR = ../../build
LIB_BUILD_DIR = $(BUILD_DIR)/$(GAME)_obj
TESTS_BUILD_DIR = $(BUILD_DIR)/tests_$(GAME)_obj

TESTS_DIR = ../../tests/$(GAME)
LIB_DIR = lib

LIB_C = $(wildcard $(LIB_DIR)/*.c)
TESTS_C = $(wildcard $(TESTS_DIR)/*.c)

LIB_O = $(patsubst %.c, $(LIB_BUILD_DIR)/%.o, $(notdir $(LIB_C)))

TEST_O = $(patsubst %.c, $(TESTS_BUILD_DIR)/%.o, $(notdir $(TESTS_C))) \
                 $(patsubst %.c, $(TESTS_BUILD_DIR)/%.o, $(notdir $(LIB_C)))

.PHONY: all clean style gcov_report test

print:
	@echo $(TEST_O)


# -------------------------- START BUILD LIB -------------------------------

build: $(LIB_O) | $(LIB_BUILD_DIR)
	$(CC) $(LIB_FLAGS) -o $(BUILD_DIR)/$(LIB) $(LIB_O)

$(LIB_BUILD_DIR)/%.o: $(LIB_DIR)/%.c | $(LIB_BUILD_DIR)
	$(CC) -c $< -o $@ $(LIB_OBJ_FLAGS) $(OPT_FLAG)

# -------------------------- END BUILD LIB ---------------------------------

remove-lib: clean
	rm -f $(BUILD_DIR)/$(LIB)
	ls $(BUILD_DIR)/*$(GAME)*.txt 1>/dev/null 2>&1 && rm -i $(BUILD_DIR)/*$(GAME)*.txt || true


# -------------------------- START BUILS TESTS --------------------------------

test: $(TEST_O)
	$(CC) -o $(TESTS_BUILD_DIR)/$@ $^ $(CHECK_FLAGS) $(CFLAGS) $(GCOV_FLAGS)
	cd $(TESTS_BUILD_DIR) && ./$@

# -- compile test files --
$(TESTS_BUILD_DIR)/%.o: $(TESTS_DIR)/%.c | $(TESTS_BUILD_DIR)
	$(CC) -c $< -o $@ $(CFLAGS)

# -- compile lib files --
$(TESTS_BUILD_DIR)/%.o: $(LIB_DIR)/%.c | $(TESTS_BUILD_DIR)
	$(CC) -c $< -o $@ $(GCOV_FLAGS) $(CFLAGS)

# -------------------------- END BUILD TESTS ----------------------------------

valgrind_test: test
	cd $(TESTS_BUILD_DIR) && valgrind --tool=memcheck --leak-check=yes --quiet ./test

$(LIB_BUILD_DIR):
	@mkdir -p $@

$(TESTS_BUILD_DIR):
	@mkdir -p $@

clean:
	rm -rf $(LIB_BUILD_DIR) $(TESTS_BUILD_DIR)

