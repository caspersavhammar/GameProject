#include "../include/enemy/ProjectileEnemy.h"

// Constructor
ProjectileEnemy::ProjectileEnemy(const Player* player) :
    Enemy(player), bow{new Bow(CollisionManager::getInstance(), this)}
{
    setTexture(TextureManager::getInstance().getTexture("assets/projectileEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    speed = 300;
    maxHP = 30;
    currentHP = maxHP;
    distanceFromPlayerToAct = 450;
}

ProjectileEnemy::~ProjectileEnemy()
{
    delete bow;
}

void ProjectileEnemy::playerWithinReach(Vector2f const& playerPos)
{
    bow->attack(playerPos);
    return;
}
