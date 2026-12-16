cmake_minimum_required(VERSION 3.3...4.2)
project(x86floor LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executable
add_executable(x86floor)
target_sources(x86floor PRIVATE
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp)
target_include_directories(x86floor PRIVATE include)