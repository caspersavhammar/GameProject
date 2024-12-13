#pragma once
#include "weapons/Attack.h"

class Projectile : public Attack
{
public:
    Projectile(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner);
    void tick(float delta) override;
    virtual void on_collision(Collider const& other) = 0;

private:
    float speed{};
};
