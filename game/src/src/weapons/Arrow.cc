#include "weapons/Arrow.h"

Arrow::Arrow(Vector2f startPos, Vector2f targetPos, Entity* owner, float speed) :
    Projectile(startPos, // startPos
        targetPos,       // targetPos
        5.f,             // ttl
        600.f,           // speed
        15,              // damage
        owner)           // owner
{
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/arrow.png"));
    // setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    setOrigin(getLocalBounds().width, getLocalBounds().height / 2);
    sf::Transformable::setRotation(std::atan2(direction.y, direction.x) * (180 / 3.141592653589793f) + 90);
    move(direction * float{50});

    // Set custom size
    sf::Vector2i desiredSize(8, 64);
    sf::Vector2u textureSize = getTexture()->getSize();
    float scaleX = static_cast<float>(desiredSize.x) / textureSize.x;
    float scaleY = static_cast<float>(desiredSize.y) / textureSize.y;

    setScale(scaleX, scaleY);
}

void Arrow::on_collision(Collider const& other)
{
    return;
}
