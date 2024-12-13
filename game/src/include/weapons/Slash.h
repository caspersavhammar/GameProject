#pragma once

// #include "enemy/MeleeEnemy.h"
// #include "entities/Collider.h"
#include "managers/TextureManager.h"
#include "weapons/Attack.h"

class Slash : public Attack
{
public:
    Slash(Vector2f startPos, Vector2f targetPos, Entity* player);
    void tick(float delta) override;
    void on_collision(Collider const& other) override;
};
