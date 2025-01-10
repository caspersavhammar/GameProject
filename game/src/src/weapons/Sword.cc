#include "weapons/Sword.h"
#include "managers/CollisionManager.h"
#include "managers/UpdateManager.h"

Sword::Sword(const Entity* owner) : Weapon(CollisionManager::getInstance(), UpdateManager::getInstance(), owner, 1000)
{
}

void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f const& targetPos, float const rotation)
{
    Slash* slash = new Slash(owner->getPosition(), targetPos, rotation, owner);
    cm.addMovableCollider(slash);
    um.addToUpdateVector(slash);
}
