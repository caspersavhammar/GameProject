#pragma once

#include "Weapon.h"

class Bow : public Weapon
{
public:
    Bow(CollisionManager& cm, Player* player);
    void attack(Vector2f targetPos) override;
};
