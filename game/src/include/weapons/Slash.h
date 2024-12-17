#pragma once

// #include "entities/Collider.h"
#include "managers/TextureManager.h"
#include "weapons/Attack.h"

class Slash : public Attack
{
public:
    Slash(Vector2f startPos, Vector2f targetPos, float const rotation, Entity* const player);
    void on_collision(Collider const& other) override;
};
