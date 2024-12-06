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
    void handleEvents(RenderWindow* window, InputManager InputManager) const;
    void handleResize(RenderWindow* window) const;
    void handleInput(const vector<InputEvent>& inputEvents);

private:
    std::stack<State*> states{};
    InputManager inputManager{};
};
