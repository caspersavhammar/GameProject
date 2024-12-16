#include "weapons/Slash.h"
#include "Common.h"

Slash::Slash(Vector2f const startPos, Vector2f const targetPos, Vector2f const _rotation, Entity* const owner) :
    Attack(startPos, // startPos
        targetPos,   // targetPos
        0.05f,       // ttl
        200.f,       // speed
        15,          // damage
        owner)       // owner
{
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/garf.png"));

    sf::Transformable::setRotation(std::atan2(_rotation.y, _rotation.x) * (180.0f / 3.14159265f) + 90);
    move(direction * float{50});
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);

    setScale(0.1, 0.1);
}

// void Slash::tick(float delta) {}

void Slash::on_collision(Collider const& other)
{
    return;
}
