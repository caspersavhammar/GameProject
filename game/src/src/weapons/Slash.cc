#include "weapons/Slash.h"

Slash::Slash(Vector2f const& startPos, Vector2f const& targetPos, float const _rotation, const Entity* owner) :
    Attack(startPos, // startPos
        targetPos,   // targetPos, not used by melee-atks
        0.05f,       // ttl
        200.f,       // speed
        15,          // damage
        owner)       // owner
{
    setTexture(AssetManager::getInstance().getTexture("assets/slash.png"));

    sf::Transformable::setRotation(_rotation);
    move(direction * float{50});
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height);
    setPosition(startPos);

    sf::Vector2i desiredSize(128, 64);
    sf::Vector2u textureSize = getTexture()->getSize();
    float scaleX = static_cast<float>(desiredSize.x) / textureSize.x;
    float scaleY = static_cast<float>(desiredSize.y) / textureSize.y;

    setScale(scaleX, scaleY);

    // setScale(0.1, 0.1);
}

void Slash::onCollision(Collider const& other)
{
    (void)other;
    return;
}
