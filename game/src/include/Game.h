#pragma once

#include "Common.h"
#include "states/StateManager.h"

/** @file Game.h
 *  @brief Creates a new SFML window and launches the StateManager.
 */

enum DisplayMode
{
    Full,
    Max,
    Small
};

/** @brief Main game class. */
class Game
{
public:
    /** @brief Default constructor. */
    Game() = default;

    /** @brief Start a new game window.
     * @param mode Fullscreen, Maximized or Small window size.
     * @returns Status code indicating program execution result.
     */
    int run(DisplayMode mode) const;
};
