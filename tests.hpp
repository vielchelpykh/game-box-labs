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

/**
 * @brief Ninth test: GameTower default constructor.
 *
 * Checks that a default tower has type GameTower,
 * starts empty, and has default dimensions.
 */
void runNinthTest();

/**
 * @brief Tenth test: adding the first box to a tower.
 *
 * Checks that the first box is successfully added,
 * the tower size becomes 1, and its geometry and
 * center of mass are initialized correctly.
 */
void runTenthTest();

/**
 * @brief Eleventh test: adding multiple boxes to a tower.
 *
 * Checks that additional boxes can be added when they fit
 * inside the tower and that the center of mass is updated.
 */
void runEleventhTest();

/**
 * @brief Twelfth test: adding a box outside the tower.
 *
 * Checks that a box that does not fit inside the tower
 * is rejected and the tower size remains unchanged.
 */
void runTwelfthTest();

/**
 * @brief Thirteenth test: removing the last box.
 *
 * Checks that removeLast() removes the most recently added
 * box and correctly updates the center of mass.
 */
void runThirteenthTest();

/**
 * @brief Fourteenth test: removing the only box.
 *
 * Checks that removing the only box leaves the tower empty
 * and restores its default geometry and center of mass.
 */
void runFourteenthTest();

/**
 * @brief Fifteenth test: clearing the tower.
 *
 * Checks that clear() removes all stored boxes and restores
 * the default dimensions, coordinates, and center of mass.
 */
void runFifteenthTest();

/**
 * @brief Sixteenth test: getLast().
 *
 * Checks that getLast() returns the most recently added box
 * and throws std::out_of_range when the tower is empty.
 */
void runSixteenthTest();

/**
 * @brief Seventeenth test: replacing the last box successfully.
 *
 * Checks that replaceLast() replaces the last box
 * and preserves the number of elements in the tower.
 */
void runSeventeenthTest();

/**
 * @brief Eighteenth test: replacing the last box unsuccessfully.
 *
 * Checks that if the replacement box does not fit,
 * the original last box remains in the tower.
 */
void runEighteenthTest();

/**
 * @brief Nineteenth test: GameTower copy constructor.
 *
 * Checks that the copied tower preserves its number of stored
 * boxes and that the copied tower has type GameTower.
 */
void runNineteenthTest();

/**
 * @brief Twentieth test: polymorphic getType().
 *
 * Checks that calling getType() through a GameBox pointer
 * correctly returns BoxType::GameTower.
 */
void runTwentiethTest();

/**
 * @brief Twenty-first test: polymorphic getSize().
 *
 * Checks that calling getSize() through a GameCase pointer
 * invokes the GameTower implementation and returns the
 * number of boxes stored in the tower.
 */
void runTwentyFirstTest();