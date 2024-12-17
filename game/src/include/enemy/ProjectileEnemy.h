#pragma once
#include "enemy/Enemy.h"
#include "weapons/Bow.h"

class ProjectileEnemy : public Enemy
{
public:
    ProjectileEnemy();
    ProjectileEnemy(const Player* player);

    Bow* bow;

private:
    void playerWithinReach(Vector2f const& playerPos) override;
};
