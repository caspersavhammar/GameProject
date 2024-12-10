#pragma once

#include "entities/Entity.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

class Attack : public Entity
{
public:
    ~Attack();
    // Attack(Vector2i startPos, Vector2i targetPos, Rect<float> size, float ttl, int damage, Entity* owner) :
    //     ttl{ttl}, targetPos{targetPos}, damage{damage}, owner{owner}, shape{size} {};
    Attack(Vector2f startPos, Vector2f targetPos, sf::Shape* shape, float ttl, int damage, Entity* owner);

    void on_collision(Entity& other) override;

protected:
    float ttl;
    Vector2i targetPos;
    int damage;
    Entity* owner;
    sf::Shape* shape;
};
