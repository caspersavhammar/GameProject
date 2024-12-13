#pragma once
#include "enemy/Enemy.h"
#include "weapons/Attack.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();

    void on_collision(Collider const& other) override;
    void on_collision(Attack const& other);
    void tick(float delta, Vector2f const& playerPos) override;
    void move(float delta, Vector2f const& playerPos) override;
};
