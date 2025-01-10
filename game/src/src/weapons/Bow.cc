#include "weapons/Bow.h"
#include "managers/CollisionManager.h"
#include "managers/UpdateManager.h"

Bow::Bow(const Entity* owner) : Weapon(CollisionManager::getInstance(), UpdateManager::getInstance(), owner, 0.5) {}

void Bow::attack(Vector2f const& targetPos)
{
    if (onCooldown())
        return;

    Arrow* arrow{new Arrow(owner->getPosition(), targetPos, owner, 200)};

    cm.addMovableCollider(arrow);
    um.addToUpdateVector(arrow);
}
