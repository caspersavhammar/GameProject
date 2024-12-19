#include "entities/Collider.h"

const sf::Shape* Collider::getHitbox() const
{
    return hitbox;
}

void Collider::setHitbox(const sf::Shape* newShape)
{
    hitbox = newShape;
}

Collider::~Collider()
{
    delete hitbox;
}
