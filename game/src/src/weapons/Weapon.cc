#include "weapons/Weapon.h"

Weapon::Weapon(CollisionManager& cm, Player* player, float cooldown) :

    cm{cm}, player{player}, cooldown{cooldown} {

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

void Weapon::attack(Vector2f const targetPos)
{
    return;
}

void Weapon::attack(Vector2f const targetPos, float const rotation)
{
    return;
}
