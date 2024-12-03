#pragma once

#include "Entity.h"

class Movable : public Entity
{
public:
    Movable() = default;
    virtual ~Movable() = default;
    virtual void move();

protected:
    float speed;
    Vector2<float> direction;
};
