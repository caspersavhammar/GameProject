#pragma once

#include "Grass.h"
#include "Wall.h"
#include "World.h"
#include <fstream>

class LevelManager
{
public:
    LevelManager() = default;

    World loadLvl(string const& lvlName);
    // intreaktivt interface?? Eller görs det i main menu?
};
