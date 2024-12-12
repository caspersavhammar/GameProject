#pragma once

#include "Common.h"

/** @file InputEvents.h
 *  @brief Struct used by InputManager and StateManager for passing user inputs.
 */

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
        Dash,
        Escape,

    } type;

    Vector2f direction;
    Vector2f mousePos;
};
