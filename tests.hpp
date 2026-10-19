/**
 * @file tests.hpp
 * @brief Declarations of test functions for GameBox and GameCase.
 *
 * Tests are only compiled and run when BUILD_TESTS is defined
 * (via CMake option -DBUILD_TESTS=ON). Implementations live in tests.cpp.
 *
 * @author Viktoriia Chelpykh
 * @date 2026-10-13
 */


#pragma once

/**
 * @brief First test: default constructor, getters, and setter.
 *
 * Checks that the default constructor creates a box with
 * width=10, length=10, title="some game", x=0, y=0.
 * Then checks that setCoordinates() correctly changes x and y.
 */
void runFirstTest();

/**
 * @brief Second test: parameterized constructor with valid input.
 *
 * Checks that a box created with valid parameters has
 * correct width, length, title, and coordinates (0, 0).
 */
void runSecondTest();

/**
 * @brief Third test: parameterized constructor with invalid input.
 *
 * Checks that the constructor throws std::invalid_argument
 * when width <= 0, length <= 0, or title is empty.
 */
void runThirdTest();

/**
 * @brief Fourth test: copy constructor.
 *
 * Checks that the copy constructor correctly copies all fields
 * and resets coordinates (x, y) to zero by default.
 */
void runFourthTest();

/**
 * @brief Fifth test: checkIntersection method.
 *
 * Checks that checkIntersection correctly detects
 * overlapping and non-overlapping boxes.
 */
void runFifthTest();

/**
 * @brief Sixth test: GameCase basics and isFit validation.
 *
 * Checks that the case is created with default capacity 5,
 * reports type GameCase, rejects a box lying outside its bounds,
 * and accepts the same box after the case is moved to cover it.
 */
void runSixthTest();


/**
 * @brief Seventh test: GameCase constructor input validation.
 *
 * Checks that the parameterized constructor throws
 * std::invalid_argument for size == 0, length == 0, or width == 0,
 * and does not throw for a valid call.
 */
void runSeventhTest();

/**
 * @brief Eighth test: GameCase copy constructor and capacity limit.
 *
 * Checks that the copy constructor copies geometry and capacity
 * but starts empty, that two identical cases intersect, and that
 * add() fills the case up to its limit.
 */
void runEighthTest();