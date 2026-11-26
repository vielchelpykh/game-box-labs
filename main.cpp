/**
 * @file main.cpp
 * @brief Entry point of the program.
 *
 * Calls the test suite and/or the console interface depending on the
 * macros defined at compile time. All actual logic lives in separate
 * translation units: box.cpp (class implementations), tests.cpp
 * (test suite), and cli.cpp (console interface).
 *
 * @author Viktoriia Chelpykh
 * @date 2026-10-13
 */


#include "box.hpp"
#include "cli.hpp"
#include "tests.hpp"


#include <iostream>


/**
 * @brief Entry point of the program.
 *
 * Runs the test suite if BUILD_TESTS is defined, and the interactive
 * console interface if CLI is defined. Both blocks are independent,
 * so the program can be built in three modes:
 *   - tests only  (-DBUILD_TESTS=ON),
 *   - CLI only    (-DCLI=ON),
 *   - both        (-DBUILD_TESTS=ON -DCLI=ON).
 *
 * @return 0 on success.
 */
int main() {
    #ifdef BUILD_TESTS
        runFirstTest();
        runSecondTest();
        runThirdTest();
        runFourthTest();
        runFifthTest();
        runSixthTest();
        runSeventhTest();
        runEighthTest();
        runNinthTest();
        runTenthTest();
        runEleventhTest();
        runTwelfthTest();
        runThirteenthTest();
        runFourteenthTest();
        runFifteenthTest();
        runSixteenthTest();
        runSeventeenthTest();
        runEighteenthTest();
        runNineteenthTest();
        runTwentiethTest();
        runTwentyFirstTest();
    #endif

    #ifdef CLI
        runCLI();
    #endif

    return 0;
}