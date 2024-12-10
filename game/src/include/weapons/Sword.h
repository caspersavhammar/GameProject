#pragma once

#include "weapons/Weapon.h"

class Sword : public Weapon
{
    // using Weapon::Weapon;

public:
    Sword(CollisionManager& cm, Player* player);
    void attack(Vector2f targetPos) override;

private:
    void setup() override;
};
