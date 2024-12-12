#include "../include/enemy/ProjectileEnemy.h"

// Constructor
ProjectileEnemy::ProjectileEnemy() : Enemy()
{
    setTexture(TextureManager::getInstance().getTexture("assets/projectileEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
}

void ProjectileEnemy::on_collision(Collider const& other) {}

void ProjectileEnemy::tick(float const& delta, Vector2f const& playerPos) {}

void ProjectileEnemy::move(float const& delta, Vector2f const& playerPos) {}

void ProjectileEnemy::loadProjectile() {}
void ProjectileEnemy::throwProjectile() {}
