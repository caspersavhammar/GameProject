#pragma once

#include "Movable.h"

class Projectile : public Movable
{
public:
    Projectile() = default;
    virtual ~Projectile() = default;

private:
    int damage;
};
