#include "weapons/Arrow.h"
#include "managers/TextureManager.h"
#include "weapons/Projectile.h"

Arrow::Arrow(Vector2f startPos, Vector2f targetPos, Entity* owner, float speed) :
    Projectile(startPos, targetPos, float{5}, float{400}, 15, owner)
{
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/garf.png"));

    rotate(std::atan2(direction.y, direction.x) * (180 / 3.14159265358979) + 90);
    move(direction * float{50});
    setOrigin(getLocalBounds().getSize().x / 2, getLocalBounds().getSize().y / 2);

    setScale(0.1, 0.1);
}

void Arrow::on_collision(Collider const& other)
{
    return;
}
