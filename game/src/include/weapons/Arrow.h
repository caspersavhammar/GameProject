#pragma once

#include "managers/TextureManager.h"
#include "weapons/Projectile.h"

class Arrow : public Projectile
{
public:
    Arrow(Vector2f startPos, Vector2f targetPos, Entity* owner, float speed);
    void onCollision(Collider const& other) override;
};
