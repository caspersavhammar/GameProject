#include "../include/enemy/ProjectileEnemy.h"

// Constructor
ProjectileEnemy::ProjectileEnemy(const Player* player) : Enemy(player)
{
    setTexture(TextureManager::getInstance().getTexture("assets/projectileEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    maxHP = 80;
    currentHP = maxHP;
    distanceFromPlayerToAct = 150;
}

void ProjectileEnemy::playerWithinReach(const Player* player)
{
    bow->attack(player->getPosition());
    return;
}