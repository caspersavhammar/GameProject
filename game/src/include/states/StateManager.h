#pragma once
#include "Common.h"
#include "GameState.h"
#include "MainMenuState.h"
#include "State.h"

class StateManager
{
public:
    States run(RenderWindow* window);

private:
    std::stack<State*> states{};
};
