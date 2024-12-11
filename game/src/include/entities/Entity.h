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

protected:
    int maxHP;
    int currentHP;
};
