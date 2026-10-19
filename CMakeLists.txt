cmake_minimum_required(VERSION 3.14)

project(
    GameTower
    DESCRIPTION "My OOP lab assignment involving building towers out of game boxes and containers."
    LANGUAGES CXX
)

add_executable(main main.cpp box.cpp tests.cpp cli.cpp)

option(BUILD_TESTS "Build with tests" OFF)
option(CLI "Use CLI" OFF)

set_target_properties(
    main PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

if(BUILD_TESTS)
    target_compile_definitions(main PRIVATE BUILD_TESTS)
endif()

if (CLI)
    target_compile_definitions(main PRIVATE CLI)
endif()
