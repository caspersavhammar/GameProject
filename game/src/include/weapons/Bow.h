#pragma once

#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Arrow.h"
#include "weapons/Weapon.h"

class Bow : public Weapon
{
public:
    Bow(CollisionManager const& cm, const Entity* owner);
    ~Bow() {};
    void attack(Vector2f const& targetPos) override;
};
