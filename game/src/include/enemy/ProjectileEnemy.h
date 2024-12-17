#pragma once
#include "enemy/Enemy.h"
#include "weapons/Bow.h"

class ProjectileEnemy : public Enemy
{
public:
    ProjectileEnemy(const Player* player);

    Bow* bow;
    void onCollision(Collider const& other) override;

private:
    void playerWithinReach(Vector2f const& playerPos) override;
};
