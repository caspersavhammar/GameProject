#include "entities/Collider.h"
#include "Common.h"

sf::FloatRect Collider::getHitbox() const
{
    float width{hitbox->getLocalBounds().width};
    float height{hitbox->getLocalBounds().height};
    return FloatRect(getPosition().x - width / 2, getPosition().y - height / 2, width, height);
}

void Collider::setHitbox(sf::Shape* const newShape)
{
    hitbox = newShape;
}

Collider::~Collider()
{
    delete hitbox;
}
