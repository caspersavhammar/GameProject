#pragma once
#include "Common.h"
#include "enemy/Enemy.h"
#include "managers/TextureManager.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();

    void on_collision(Entity& other) override;
    void tick(float const& delta, Vector2f const& playerPos) override;
    void move(float const& delta, Vector2f const& playerPos);
};