#include "../include/enemy/ProjectileEnemy.h"

// Constructor
ProjectileEnemy::ProjectileEnemy() : Enemy()
{
    setTexture(TextureManager::getInstance().getTexture("assets/projectileEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
}

void ProjectileEnemy::on_collision(Collider const& other) {}

void ProjectileEnemy::tick(float const& delta, Vector2f const& playerPos)
{
    move(delta, playerPos);
}

void ProjectileEnemy::move(float const& delta, Vector2f const& playerPos)
{
    if (countDown <= 0)
    {
        direction = playerPos - getPosition();

        // Normalize the target vector
        if ((direction.x != 0 || direction.y != 0))
        {
            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            direction /= length;
        }

        // Reset the timer
        countDown = updateFrequency;
        distance = std::sqrt((playerPos.x - getPosition().x) * (playerPos.x - getPosition().x) +
                             (playerPos.y - getPosition().y) * (playerPos.y - getPosition().y));
    }

    // Move the object towards the target at a constant speed
    if (distance > 250.f)
    {
        setPosition(getPosition() + (direction * speed * delta));
    }

    countDown -= delta;
}

void ProjectileEnemy::loadProjectile()
{
    if (true)
    {
        throwProjectile();
    }
}

void ProjectileEnemy::throwProjectile() {}
