#pragma once
#include "enemy/Enemy.h"
#include "weapons/Bow.h"

class ProjectileEnemy : public Enemy
{
public:
    ProjectileEnemy();
    ProjectileEnemy(const Player* player);

    Bow* bow;
    void onCollision(Collider const& other) override;
    void tick(float delta, Vector2f const& playerPos) override;
    void move(float delta, Vector2f const& playerPos) override;

private:
    void playerWithinReach(Vector2f const& playerPos) override;
};
