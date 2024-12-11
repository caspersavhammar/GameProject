#pragma once
#include "enemy/Enemy.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();

    void on_collision(Entity& other) override;
    void tick(float const& delta, Vector2f const& playerPos) override;
    void move(float const& delta, Vector2f const& playerPos); // Not the same as Sprite->move()
};