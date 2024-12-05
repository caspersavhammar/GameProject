#pragma once

#include "Entity.h"

class Movable : public Entity
{
public:
    Movable() = default;
    virtual ~Movable() = default;

    virtual void move(Vector2<float> newPos);
    virtual bool canMove(Vector2<float> newPos);

protected:
    Vector2<float> pos;
    Vector2<float> direction;
    float speed;
};
