PROJECT_NAME=BrickGame_s21

CLI = brickgame_cli
DESKTOP = brickgame_desktop

BRICK_DIR = brick_game
GUI_DIR = gui

SNAKE_DIR = $(BRICK_DIR)/snake/
TETRIS_DIR = $(BRICK_DIR)/tetris/

CLI_DIR = $(GUI_DIR)/cli/
DESKTOP_DIR = $(GUI_DIR)/desktop/

BUILD_DIR = build
COVERAGE_DIR = coverage

.PHONY: all clean style gcov_report install dvi

all: install

install:
	$(MAKE) -C $(SNAKE_DIR) build
	$(MAKE) -C $(TETRIS_DIR) build
	$(MAKE) -C $(CLI_DIR) build
	$(MAKE) -C $(DESKTOP_DIR) build

uninstall: clean
	$(MAKE) -C $(SNAKE_DIR) remove-lib
	$(MAKE) -C $(TETRIS_DIR) remove-lib
	$(MAKE) -C $(CLI_DIR) remove-cli
	$(MAKE) -C $(DESKTOP_DIR) remove-desktop


run_cli: $(BUILD_DIR)/$(CLI)
	cd $(BUILD_DIR) && ./$(CLI)

run_desktop: $(BUILD_DIR)/$(DESKTOP)
	cd $(BUILD_DIR) && ./$(DESKTOP)

.IGNORE: test

gcov_report: test
	mkdir -p coverage
	lcov --capture --directory . --output-file coverage/info.info --include "$(BRICK_DIR)/*"
	genhtml coverage/info.info -o coverage/html
	echo -e "\n\nCoverage report generated at:\n\
	\033[33m Linux - $(COVERAGE_DIR)/html/index.html \033[0m\n\
	\033[33m Windows - '$(COVERAGE_DIR)\html\index.html\033[0m'"

dvi:
	cd dvi && pdflatex description.tex
	cd dvi && rm -f *.aux *.log

dist: install clean
	mkdir -p $(PROJECT_NAME)
	cp -a build/* $(PROJECT_NAME)/
	tar -cvzf $(PROJECT_NAME).tgz $(PROJECT_NAME)
	rm -rf $(PROJECT_NAME)

clean:
	$(MAKE) -C $(SNAKE_DIR) clean
	$(MAKE) -C $(TETRIS_DIR) clean
	$(MAKE) -C $(CLI_DIR) clean
	$(MAKE) -C $(DESKTOP_DIR) clean
	rm -rf $(COVERAGE_DIR)

test:
	$(MAKE) -C $(SNAKE_DIR) test
	$(MAKE) -C $(TETRIS_DIR) test

valgrind_test: $(TEST_TARGET)
	$(MAKE) -C $(SNAKE_DIR) valgrind_test
	$(MAKE) -C $(TETRIS_DIR) valgrind_test

my_cppcheck:
	cppcheck --suppress=missingIncludeSystem .

style:
	find . -name "*.c" -exec clang-format -i {} +
	find . -name "*.cpp" -exec clang-format -i {} +
	find . -name "*.h" -exec clang-format -i {} +

# Help Target
help:
	@echo "Ниже приведены доступные цели этого makefile: "
	@echo "... all (установка игр)"
	@echo "... install (установка игр)"
	@echo "... uninstall (удаление игр)"
	@echo "... run_cli (запуск консольной версии игры)"
	@echo "... run_desctop (запуск десктопной версии игры)"
	@echo "... gcov_report (создание отчета о покрытии тестами)"
	@echo "... dvi (генерация файла документации в формате pdf)"
	@echo "... dist (создание архива с файлами игры)"
	@echo "... clean (удаление временных файлов)"
	@echo "... test (запуск тестов)"
	@echo "... valgrind_test (проверка на утечки памяти)"
	@echo "... my_cppcheck_all (проверка cppcheck)"
	@echo "... style (приведение кода в соответствии стилю указанному в .clang-format)"

.PHONY : help
