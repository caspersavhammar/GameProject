#pragma once

#include "managers/TextureManager.h"
#include "weapons/Projectile.h"

class Arrow : public Projectile
{
public:
    Arrow(Vector2f const& startPos, Vector2f const& targetPos, const Entity* owner, float const speed);
    void onCollision(Collider const& other) override;
};
