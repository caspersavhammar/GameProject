#include "enemy/MeleeEnemy.h"

MeleeEnemy::MeleeEnemy(const Player* player) : Enemy(player)
{
    setTexture(TextureManager::getInstance().getTexture("assets/meleeEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    maxHP = 80;
    currentHP = maxHP;
    distanceFromPlayerToAct = 50;
}

void MeleeEnemy::playerWithinReach(Vector2f const& playerPos)
{
    (void)playerPos;
    return;
}
