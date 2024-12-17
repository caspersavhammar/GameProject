#include "weapons/Bow.h"

Bow::Bow(CollisionManager const& cm, const Entity* owner) : Weapon(cm, owner, 0.5) {}

void Bow::attack(Vector2f const& targetPos)
{
    if (onCooldown())
        return;

    CollisionManager cm{CollisionManager::getInstance()};

    Arrow* arrow{new Arrow(owner->getPosition(), targetPos, owner, 200)};
    cm.addMovableCollider(arrow);
}
