#pragma once
#include "Common.h"
#include "MainMenuState.h"
#include "LevelState.h"
#include "GameState.h"
#include "PauseState.h"
#include "UpgradeState.h"
#include "GameOverState.h"
#include "State.h"
#include "managers/InputManager.h"

class StateManager
{
public:
    StateManager(RenderWindow* window);
    ~StateManager();

    int run();

    void limitFrameRate(Clock const& clock, Time const& target) const;
    void updateInputState(State* current);

    void handeStateChange(States const result);
    void handleEvents() const;
    void handleResize() const;
    void handleInput(InputManager const& inputManager);

    void pushState(State* state);
    void popState();

private:
    RenderWindow* window;
    std::stack<State*> states{};
    InputManager inputManager{};
};
