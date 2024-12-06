#pragma once

#include "Entity.h"

class Projectile : public Entity
{
public:
    Projectile() = default;
    virtual ~Projectile() = default;

private:
    int damage;
};
