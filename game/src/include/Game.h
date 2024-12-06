#pragma once
#include "Common.h"
#include "states/StateManager.h"

enum DisplayMode
{
    Full,
    Max,
    Small
};

class Game
{
public:
    Game() = default;
    int run(DisplayMode mode) const;
};
