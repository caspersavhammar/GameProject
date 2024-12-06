#pragma once

#include "Common.h"

struct InputEvent
{
    enum Type
    {
        Attack,
        Pause,
        Move,
        Shoot,
        Enter,
        Escape
    } type;

    Vector2f direction;
    Vector2i mousePos;
};