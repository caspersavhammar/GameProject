#pragma once

#include "weapons/Attack.h"

class Projectile : public Attack
{
public:
    Projectile(Vector2f const& startPos, Vector2f const& targetPos, float const ttl, float const speed,
        int const damage, const Entity* owner);
    void tick(float delta) override;

private:
    float speed{};
};
