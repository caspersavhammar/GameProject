#pragma once
#include "Common.h"
#include "GameState.h"
#include "MainMenuState.h"
#include "State.h"
#include "input/InputManager.h"

class StateManager
{
public:
    int run(RenderWindow* window);

private:
    std::stack<State*> states{};
    InputManager inputManager{};
};
