cmake_minimum_required(VERSION 3.16)
project(F20Translator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8 /W4)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_executable(f20
    src/main.cpp
    src/token.cpp
    src/tables.cpp
    src/lexer.cpp
    src/parser.cpp
)