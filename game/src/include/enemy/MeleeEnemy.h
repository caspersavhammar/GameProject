#pragma once
#include "Functions.h"
#include "enemy/Enemy.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy();
    MeleeEnemy(const Player* player);

private:
    void playerWithinReach(Vector2f const& playerPos) override;
};
