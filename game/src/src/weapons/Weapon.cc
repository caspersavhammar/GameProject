#include "weapons/Weapon.h"

Weapon::Weapon(CollisionManager& cm, Player* player, float cooldown) :

    cm{cm}, player{player}, cooldown{cooldown} {

    };
