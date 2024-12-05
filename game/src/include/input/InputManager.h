#pragma once
#include "Common.h"
#include "player/Player.h"
#include "states/State.h"

class InputManager
{
public:
    void tick();
    State* currentState{};

private:
    Vector2<int> input{};
    void notify();
};
