#pragma once
#include "Common.h"
#include "player/Player.h"
#include "states/State.h"

class InputManager
{
public:
    void tick();

    State* getGameState() const { return currentState; }
    void setGameState(State* state) { currentState = state; }

private:
    void handleKeyboardInput();
    void handleMouseInput();
    void notify() const;

    Vector2f input{};
    Vector2i mousePos{};

    bool attackPressed{};
    bool shootPressed{};
    bool pausePressed{};
    bool enterPressed{};

    State* currentState{};
};
