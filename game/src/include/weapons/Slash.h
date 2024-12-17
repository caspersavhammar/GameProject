#pragma once

// #include "entities/Collider.h"
#include "managers/TextureManager.h"
#include "weapons/Attack.h"

class Slash : public Attack
{
public:
    Slash(Vector2f const& startPos, Vector2f const& targetPos, float const rotation, const Entity* player);
    void on_collision(Collider const& other) override;
};
