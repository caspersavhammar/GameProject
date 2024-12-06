#pragma once

#include "Common.h"

struct InputEvent
{
    enum Type
    {
        Attack,
        Pause,
        Move,
        Shoot
    } type;

    Vector2f direction;
};