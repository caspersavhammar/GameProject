#include "weapons/Sword.h"

Sword::Sword(const CollisionManager& cm, const Entity* owner) : Weapon(cm, owner, 10) {}

void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f const& targetPos, float const rotation)
{
    CollisionManager cm{CollisionManager::getInstance()};
    Slash* slash = new Slash(owner->getPosition(), targetPos, rotation, owner);
    cm.addStationaryCollider(slash);
}
