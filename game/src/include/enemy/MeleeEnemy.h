#pragma once
#include "Functions.h"
#include "enemy/Enemy.h"
#include "weapons/Attack.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();

    void on_collision(Collider const& other) override;
    void onAttacked(int const damage) override;
    void tick(float delta, Vector2f const& playerPos) override;
    void move(float delta, Vector2f const& playerPos) override;
    void bounceBack(float delta) override;
};
