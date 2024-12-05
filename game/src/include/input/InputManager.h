#ifndef INPUTMANAGER_H
#define INPUTMANAGER_H

#include "../Common.h"
#include "../player/Player.h"

class InputManager
{
public:
    Player* player;
    void tick(float delta);

private:
    Vector2<int> input{};
    void notify();
};

#endif