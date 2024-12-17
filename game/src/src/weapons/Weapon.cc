#include "weapons/Weapon.h"

Weapon::Weapon(CollisionManager const& cm, const Entity* _owner, float cooldown) :

    cm{cm}, owner{_owner}, cooldown{cooldown} {

    };

bool Weapon::onCooldown()
{
    auto now{
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())};
    if ((now - lastActivation).count() > cooldown * 1000)
    {
        lastActivation = now;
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
