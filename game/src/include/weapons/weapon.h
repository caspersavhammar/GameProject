#pragma once

#include "Common.h"

class Weapon
{
public:
    virtual void attack() = 0;
    Weapon(Vector2<float> pos, Vector2<float> targetpos) : pos{pos}, targetpos{targetpos} {};

private:
    Vector2<float> pos;
    Vector2<float> targetpos;
};
