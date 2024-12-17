#include "weapons/Projectile.h"

Projectile::Projectile(Vector2f const& startPos, Vector2f const& targetPos, float const ttl, float const speed,
    int const damage, const Entity* owner) : Attack(startPos, targetPos, ttl, speed, damage, owner), speed{speed}

{
}

void Projectile::tick(float delta)
{
    ttl -= delta;
    if (ttl < 0)
    {
        destroy();
    }

    move(direction * speed * delta);
}
