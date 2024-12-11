#pragma once
#include "weapons/Attack.h"

class Projectile : public Attack
{
public:
    using Attack::Attack;
    void tick(float delta) override;
};
