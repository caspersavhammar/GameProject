#pragma once

#include "Sprite.h"

class Entity : public Sprite
{
public:
    Entity() = default;
    virtual ~Entity() = default;
    virtual void on_collision(Entity& other) = 0;

protected:
    Rect<float> collider;
    int currentHP;
    int maxHP;
};
