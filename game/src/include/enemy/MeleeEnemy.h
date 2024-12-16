#pragma once
#include "Functions.h"
#include "enemy/Enemy.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();

    void tick(float delta, Vector2f const& playerPos) override;
    void move(float delta, Vector2f const& playerPos) override;
    void on_collision(Collider const& other) override;
    void onAttacked(int const damage) override;

private:
    void bounceBack(float delta) override;
};
