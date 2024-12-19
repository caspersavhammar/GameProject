#pragma once

#include "enemy/Enemy.h"
#include "weapons/Bow.h"

class ProjectileEnemy : public Enemy
{
public:
    ProjectileEnemy(const Player* player);
    ~ProjectileEnemy();

    void move(float delta, Vector2f const& playerPos);
    Bow* bow;

private:
    void playerWithinReach(Vector2f const& playerPos) override;
};
