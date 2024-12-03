#pragma once

#include "Movable.h"

class Projectile : public Sprite
{
public:
    Projectile() = default;
    virtual ~Projectile() = default;

private:
    int damage;
};
