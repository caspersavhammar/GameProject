#pragma once

#include "Entity.h"

class Movable : public Entity
{
public:
    Movable() = default;
    virtual ~Movable() = default;

    virtual void tick(float delta);
    virtual void move(Vector2f newPos, float delta);
    virtual bool canMove(Vector2f newPos);

protected:
    Vector2f pos;
    Vector2f direction;
    float speed;
};
