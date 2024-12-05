#pragma once
#include "Common.h"
#include "GameState.h"
#include "MainMenuState.h"
#include "State.h"

class StateManager
{
public:
    int run(RenderWindow* window);

private:
    std::stack<State*> states{};
};
