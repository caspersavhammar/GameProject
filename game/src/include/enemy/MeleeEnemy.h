#pragma once
#include "Attack.h"
#include "enemy/Enemy.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();

    void on_collision(Collider const& other) override;
    void on_collision(Attack const& other);
    void tick(float const& delta, Vector2f const& playerPos) override;
    void tick(float delta) override;
    void move(float const& delta, Vector2f const& playerPos);
};
