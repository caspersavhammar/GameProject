#include "Game.h"

/** @mainpage TDP005 Game Documentation
 * @section intro Introduction
 * A 2D action game built with SFML where players fight enemies, level up, and upgrade their abilities.
 *
 * @section features Key Features
 * - Player movement and combat system
 * - Enemy logic and spawning mechanics
 * - Experience and leveling system
 * - Multiple game states
 * - Upgrade system
 *
 * @section usage Building and Running
 * See README.md for build instructions and controls
 */

/** @file main.cc
 *  @brief Main entry point for the game. Creates a new Game object.
 */

/**
 *  @brief The entry point of the application.
 *  @return Status code indicating program execution result.
 *  @details Initializes and runs the game with specified display mode.
 */
int main()
{
    Game game{};
    return game.run(DisplayMode::Small);
}
