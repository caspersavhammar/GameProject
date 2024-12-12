#pragma once

#include "Grass.h"
#include "Wall.h"
#include "World.h"
#include <fstream>
#include <iostream>

/** @file LevelManager.h
 *  @brief Handles loading and parsing of level files into game worlds.
 */

/** @brief Load new levels from disk. */
class LevelManager
{
public:
    /** @brief Default constructor. */
    LevelManager() = default;

    /** @brief Load and parse a level file into a World object.
     *  @param lvlName Name of the level file to load.
     *  @returns Constructed World object from level file.
     */
    World loadLvl(string const& lvlName);
};
