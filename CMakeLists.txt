cmake_minimum_required(VERSION 3.20)
project(gpa_calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(gpa_calculator
    main.cpp
    app.cpp
    table.cpp
)

target_compile_options(gpa_calculator PRIVATE -Wall -Wextra)
