#pragma once

#include "Attack.h"
#include "Projectile.h"
class Arrow : public Projectile
{
public:
    Arrow(Vector2f startPos, Vector2f targetPos, Entity* owner, float speed);
};
