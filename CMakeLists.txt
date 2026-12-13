cmake_minimum_required(VERSION 4.3.0)
project(my-rogue-like-c C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(game src/game.c
    include/game.h
    src/map.c
    src/terminal.c
    include/terminal.h
    include/dungeon.h
    src/dungeon.c)
target_include_directories(game PRIVATE include)
target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined) 
target_link_options(game PRIVATE -fsanitize=address,undefined)