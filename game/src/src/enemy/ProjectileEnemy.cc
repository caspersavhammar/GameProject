#include "enemy/ProjectileEnemy.h"

ProjectileEnemy::ProjectileEnemy(const Player* player) :
    Enemy(player), bow{new Bow(CollisionManager::getInstance(), this)}, fireRateThrottle{1.f}
{
    setTexture(AssetManager::getInstance().getTexture("assets/sprites/ProjectileEnemy.png"));
    setTextureRect(animation.imgIndex);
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

void ProjectileEnemy::playerWithinReach(Vector2f const& playerPos, float const delta)
{
    fireRateThrottle -= delta;

    if (fireRateThrottle <= 0)
    {
        bow->attack(playerPos);
        fireRateThrottle = 1.f;
    }
    return;
}
