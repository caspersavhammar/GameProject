#pragma once

#include "Common.h"
#include "entities/Entity.h"
#include "managers/CollisionManager.h"
#include <SFML/Graphics/Rect.hpp>

class Attack : public Entity
{
public:
    ~Attack();
    Attack(sf::Rect<int> pos);
    // Attack(Vector2i startPos, Vector2i targetPos, Rect<float> size, float ttl, int damage, Entity* owner) :
    // ttl{ttl}, targetPos{targetPos}, damage{damage}, owner{owner}, shape{size} {};

    void on_collision(Entity& other) override;

private:
    float ttl;
    Vector2i targetPos;
    int damage;
    Entity* owner;
    Rect<float> shape;
};
