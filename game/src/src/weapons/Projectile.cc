#include "weapons/Projectile.h"

void Projectile::tick(float delta)
{
    ttl -= delta;
    if (ttl < 0)
    {
        destroy();
    }

    move(direction * speed * delta);
}
