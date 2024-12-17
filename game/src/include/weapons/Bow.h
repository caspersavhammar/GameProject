#pragma once

#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Arrow.h"
#include "weapons/Weapon.h"

class Bow : public Weapon
{
public:
    Bow(CollisionManager& cm, Player* player);
    void attack(Vector2f const targetPos) override;
    // void attack(Vector2f const targetPos, float const rotation) override;
};
