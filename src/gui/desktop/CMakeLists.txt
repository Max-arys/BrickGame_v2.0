cmake_minimum_required(VERSION 3.16)
project(brickgame_desktop)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(CMAKE_AUTOMOC ON)

# Все исходные файлы
set(SOURCES
    main.cpp
    main_window.cpp
    game_widget.cpp
    game_loader.cpp
    game_controller.cpp
)

# Создаем исполняемый файл
add_executable(brickgame_desktop ${SOURCES})

# Настройка уровня оптимизации
target_compile_options(brickgame_desktop PRIVATE "-O2")


# Подключаем Qt6
target_link_libraries(brickgame_desktop Qt6::Core Qt6::Widgets)

# Устанавливаем стандарт C++
set_target_properties(brickgame_desktop PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)
