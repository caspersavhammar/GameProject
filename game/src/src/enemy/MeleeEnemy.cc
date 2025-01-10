#include "enemy/MeleeEnemy.h"

MeleeEnemy::MeleeEnemy(const Player* player) : Enemy(player)
{
    setTexture(AssetManager::getInstance().getTexture("assets/sprites/MeleeEnemy.png"));
    setTextureRect(animation.imgIndex);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    maxHP = 30;
    currentHP = maxHP;
    distanceFromPlayerToAct = 50;
}

MeleeEnemy::~MeleeEnemy() {}

void MeleeEnemy::playerWithinReach(Vector2f const& playerPos, float const delta)
{
    (void)playerPos;
    (void)delta;
    return;
}
