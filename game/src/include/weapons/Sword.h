#pragma once

#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Slash.h"
#include "weapons/Weapon.h"

class Sword : public Weapon
{
public:
    Sword(CollisionManager const& cm, const Entity* owner);
    ~Sword() = default;
    void attack(Vector2f const& targetPos, float const rotation) override;

private:
    void setup() override;
};
