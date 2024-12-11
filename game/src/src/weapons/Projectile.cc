#include "weapons/Projectile.h"

Projectile::Projectile(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner) :
    Attack(startPos, targetPos, ttl, speed, damage, owner), speed{speed}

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
