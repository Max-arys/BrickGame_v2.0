CLI = brickgame_cli
TETRIS_LIB = libtetris.so

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
OPT_FLAG = -O2
NCURS_FLAGS = -lncurses

BUILD_DIR = ../../build
CLI_BUILD_DIR = $(BUILD_DIR)/cli_obj

CLI_DIR = .

CLI_C = $(wildcard $(CLI_DIR)/*.c) 
CLI_O = $(patsubst %.c, $(CLI_BUILD_DIR)/%.o, $(notdir $(CLI_C)))


build: $(CLI_O) | $(BUILD_DIR)
	gcc -o $(BUILD_DIR)/$(CLI) $(CLI_O) $(CFLAGS) $(NCURS_FLAGS) -ldl

$(CLI_BUILD_DIR)/%.o: $(CLI_DIR)/%.c | $(CLI_BUILD_DIR)
	$(CC) -c $< -o $@ $(CFLAGS) $(OPT_FLAG)

remove-cli: clean
	rm -f $(BUILD_DIR)/$(CLI)

$(BUILD_DIR):
	@mkdir -p $@

$(CLI_BUILD_DIR):
	@mkdir -p $@

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem *.c

clean:
	rm -rf $(CLI_BUILD_DIR)
