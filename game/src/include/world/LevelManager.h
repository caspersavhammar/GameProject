#pragma once

#include <fstream>
#include <iostream>
#include "World.h"
#include "Wall.h"
#include "Grass.h"

class LevelManager
{
public:
    LevelManager() = default;

    World loadLvl(string const& lvlName);
    // intreaktivt interface?? Eller görs det i main menu?

};