/**
 * @file cli.hpp
 * @brief Declarations of the console interface functions.
 *
 * Provides an interactive command-line interface for creating and
 * inspecting GameBox and GameCase objects. The CLI is only compiled
 * and run when the CLI macro is defined (via CMake option -DCLI=ON).
 * Implementations live in cli.cpp.
 *
 * @author Viktoriia Chelpykh
 * @date 2026-10-13
 */


#pragma once


/**
 * @brief Prints the list of available commands to standard output.
 *
 * Displays all menu options, grouped by category (game boxes, game cases,
 * and utility commands), so the user can see what actions are available.
 */
void viewOptions();


/**
 * @brief Runs the interactive command-line interface.
 *
 * Repeatedly reads a command number from standard input and executes
 * the corresponding action until the user enters 0 to exit. Maintains
 * maps of created boxes and cases keyed by their unique IDs. All errors
 * (e.g. unknown ID, invalid option) are reported to standard output
 * without terminating the program.
 */
void runCLI();

/**
 * @brief Prints the current physical and virtual memory usage of the program.
 *
 * Reads memory information from /proc/self/status (Linux).
 * If the file cannot be opened, prints an error message.
 *
 * @note VmRSS represents physical memory usage, while VmSize represents
 *       virtual memory usage.
 */
void printMemoryUsage();