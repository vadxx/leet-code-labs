cmake_minimum_required(VERSION 3.10)
project(leet LANGUAGES C CXX)

add_compile_options(
    -fcolor-diagnostics
    -fno-omit-frame-pointer
    -Wall -Wextra -Werror
    -Wpedantic -Wshadow -Wconversion -Wsign-conversion 
    -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wundef -Wredundant-decls
)

add_executable(${CMAKE_PROJECT_NAME} src/main.cpp)

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE -fsanitize=signed-integer-overflow -g)
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE -fsanitize=signed-integer-overflow)