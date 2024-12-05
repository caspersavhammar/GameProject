#pragma once

#include "Collider.h"

class Entity : public Collider
{
public:
    Entity() = default;
    virtual ~Entity() = default;
    virtual void on_collision(Collider& other) = 0;

protected:
    Rect<float> collider;
    int currentHP;
    int maxHP;
};
