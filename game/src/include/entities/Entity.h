#pragma once
#include "Common.h"

class Entity : public Sprite
{
public:
    Entity() = default;
    Entity(Vector2i pos);
    ~Entity() = default;

    int getHP() const { return currentHP; }
    int getMaxHP() const { return maxHP; }

    virtual void on_collision(Entity& other) = 0;

protected:
    int maxHP;
    int currentHP;
};
