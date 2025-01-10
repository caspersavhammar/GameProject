#include "weapons/Projectile.h"

Projectile::Projectile(Vector2f const& startPos, Vector2f const& targetPos, float const ttl, float const speed,
    int const damage, const Entity* owner) : Attack(startPos, targetPos, ttl, speed, damage, owner), speed{speed}

{
}

bool Projectile::tick(float delta)
{
    if (dead)
        return false;

    ttl -= delta;
    if (ttl < 0)
    {
        return false;
        dead = true;
    }
    move(direction * speed * delta);
    return true;
}
