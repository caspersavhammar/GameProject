#include "entities/Collider.h"
#include "Common.h"

sf::FloatRect Collider::getHitbox() const
{
    float width{hitbox->getLocalBounds().width};
    float height{hitbox->getLocalBounds().height};
    return FloatRect(getPosition().x, getPosition().y, width, height);
}

void Collider::setHitbox(sf::Shape* const newShape)
{
    hitbox = newShape;
    hitbox->setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
}

Collider::~Collider()
{
    delete hitbox;
}
