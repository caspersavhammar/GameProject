#include "weapons/Weapon.h"

Weapon::Weapon(CollisionManager const& cm, UpdateManager const& um, const Entity* _owner, float cooldown) :

    cm{cm}, um{um}, owner{_owner}, cooldown{cooldown} {

    };

Weapon::~Weapon() {}
bool Weapon::onCooldown()
{
    if (cooldownClock.getElapsedTime().asSeconds() > cooldown)
    {
        cooldownClock.restart();
        return false;
    }
    return true;
}

void Weapon::attack(Vector2f const& targetPos)
{
    (void)targetPos;
    return;
}

void Weapon::attack(Vector2f const& targetPos, float const rotation)
{
    (void)targetPos;
    (void)rotation;
    return;
}
