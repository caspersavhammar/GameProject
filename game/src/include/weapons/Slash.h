#pragma once

// #include "entities/Collider.h"
#include "managers/TextureManager.h"
#include "weapons/Attack.h"

class Slash : public Attack
{
public:
    Slash(Vector2f const startPos, Vector2f const targetPos, Vector2f const rotation, Entity* const player);
    // void tick(float delta) override;
    void on_collision(Collider const& other) override;
};
