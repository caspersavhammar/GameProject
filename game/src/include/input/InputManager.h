#ifndef INPUTMANAGER_H
#define INPUTMANAGER_H

#include "Common.h"
#include "player/Player.h"
#include "states/State.h"

class InputManager
{
public:
    void tick();
    State* currentGState;

private:
    Vector2<int> input{};
    void notify();
};

#endif