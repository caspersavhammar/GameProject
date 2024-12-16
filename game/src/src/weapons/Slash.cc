#include "weapons/Slash.h"

Slash::Slash(Vector2f startPos, Vector2f targetPos, Entity* owner) :
    Attack(startPos, // startPos
        targetPos,   // targetPos
        0.05f,       // ttl
        200.f,       // speed
        15,          // damage
        owner)       // owner
{
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/garf.png"));

    rotate(std::atan2(direction.y, direction.x) * (180 / 3.14159265358979) + 90);
    move(direction * float{50});
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);

    setScale(0.1, 0.1);
}

// void Slash::tick(float delta) {}

void Slash::on_collision(Collider const& other)
{
    return;
}
