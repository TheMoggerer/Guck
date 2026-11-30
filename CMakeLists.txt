cmake_minimum_required(VERSION 3.16)

project(GuckLanguage VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_subdirectory(Compiler)
add_subdirectory(CLI)
add_subdirectory(Editor)