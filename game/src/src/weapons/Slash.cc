#include "weapons/Slash.h"
#include "Common.h"

Slash::Slash(Vector2f const startPos, Vector2f const targetPos, float const _rotation, Entity* const owner) :
    Attack(startPos, // startPos
        targetPos,   // targetPos, not used by melee-atks
        _rotation,
        0.05f, // ttl
        200.f, // speed
        15,    // damage
        owner) // owner
{
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/garf.png"));

    sf::Transformable::setRotation(_rotation);
    move(direction * float{50});
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);

    setScale(0.1, 0.1);
}

void Slash::on_collision(Collider const& other)
{
    return;
}
