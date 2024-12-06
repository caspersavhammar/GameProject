#pragma once

#include "Common.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

class Entity : public Sprite
{
public:
    Entity() = default;
    Entity(Vector2<int> pos, Vector2<int> size)
    {
        this->setTextureRect(*(new IntRect{0, 0, size.x, size.y}));
        this->setPosition(pos.x, pos.y);
    };
    ~Entity() = default;
    virtual void on_collision(Sprite& other) = 0;
    int getHP() { return currentHP; }

protected:
    int currentHP;
    int maxHP;
};
