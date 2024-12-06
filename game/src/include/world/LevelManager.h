#pragma once

#include "Grass.h"
#include "Wall.h"
#include "World.h"
#include <fstream>
#include <iostream>

class LevelManager
{
public:
    LevelManager() = default;
    World loadLvl(string const& lvlName);
};
