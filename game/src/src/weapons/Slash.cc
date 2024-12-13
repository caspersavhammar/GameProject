#include "weapons/Slash.h"
#include "enemy/MeleeEnemy.h"
#include "managers/TextureManager.h"
#include "weapons/Attack.h"

Slash::Slash(Vector2f startPos, Vector2f targetPos, Entity* owner) :
    Attack(startPos, targetPos, float{0.05}, float{200}, 15, owner)
{
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/garf.png"));

    rotate(std::atan2(direction.y, direction.x) * (180 / 3.14159265358979) + 90);
    move(direction * float{50});
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);

    setScale(0.1, 0.1);
}

void Slash::on_collision(Collider const& other)
{
    return;
}
