cmake_minimum_required(VERSION 3.16)
project(FidelityApp)

set(CMAKE_CXX_STANDARD 17)

add_executable(FidelityApp 
    src/main.cpp 
    src/Database.cpp
    src/sqlite3.c
)

target_include_directories(FidelityApp PRIVATE include)