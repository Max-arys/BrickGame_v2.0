DESK = brickgame_desktop
BUILD_DIR = ../../build
DESK_BUILD_DIR = $(BUILD_DIR)/desktop_build

# Путь для запуска cmake в директории DESK_BUILD_DIR с настройками из cli/decktop
PATH_CMAKE = ../../gui/desktop

build: | $(DESK_BUILD_DIR)
	cd $(DESK_BUILD_DIR) && cmake $(PATH_CMAKE) && make && mv $(DESK) ../$(DESK)

remove-desktop: clean
	rm -f $(BUILD_DIR)/$(DESK)

$(DESK_BUILD_DIR):
	@mkdir -p $@

clean:
	rm -rf $(DESK_BUILD_DIR)
