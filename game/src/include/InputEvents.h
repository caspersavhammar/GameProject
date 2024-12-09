#pragma once

#include "Common.h"

struct InputEvent
{
    enum Type
    {
        Move,
        Up,
        Right,
        Down,
        Left,
        Attack,
        Shoot,
        LClick,
        RClick,
        Pause,
        Enter,
        Escape,

    } type;

    Vector2f direction;
    Vector2i mousePos;
};
