#pragma once
#include "weapons/Attack.h"
#include <SFML/System/Vector2.hpp>

class Projectile : public Attack
{
public:
    Projectile(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner);
    void tick(float delta) override;

private:
    float speed{};
};
