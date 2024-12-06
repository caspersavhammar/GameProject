#pragma once

#include "Common.h"

class Weapon
{
public:
    virtual void attack() = 0;
    Weapon(Vector2f pos, Vector2f targetpos) : pos{pos}, targetpos{targetpos} {};

private:
    Vector2f pos;
    Vector2f targetpos;
};
