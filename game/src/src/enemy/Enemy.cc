#include "enemy/Enemy.h"

void Enemy::onCollision(Collider const& other)
{
    const Attack* attack = dynamic_cast<const Attack*>(&other);

    if (attack)
    {
        onAttacked(attack->damage);
    }
}

void Enemy::onAttacked(int const damage)
{
    if (immortal)
    {
        return;
    }

    currentHP -= damage;

    // Enemy death
    if (currentHP <= 0)
    {
        activeInTheField = false;
        currentHP = maxHP;
        return;
    }

    immortal = true;
}

void Enemy::tick(float delta, Vector2f const& playerPos)
{
    if (immortal)
    {
        immortalTime += delta;

        if (immortalTime >= immortalDuration)
        {
            immortalTime = immortalDuration;
            immortal = false;
        }

        float easedX = easeOutExpo(immortalTime, getPosition().x, getPosition().x, immortalDuration);
        float easedY = easeOutExpo(immortalTime, getPosition().y, getPosition().y, immortalDuration);
        Vector2f easedPosition{easedX, easedY};
    }
    else
    {
        move(delta, playerPos);
    }
}

void Enemy::move(float delta, Vector2f const& playerPos)
{
    // Update the playerPos at predetermined intervals, rather than every frame
    if (countDown <= 0)
    {
        direction = playerPos - getPosition();

        distance = std::sqrt((playerPos.x - getPosition().x) * (playerPos.x - getPosition().x) +
                             (playerPos.y - getPosition().y) * (playerPos.y - getPosition().y));

        // Normalize the target vector
        if ((direction.x != 0 || direction.y != 0))
        {
            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            direction /= length;
        }

        // Reset the timer
        countDown = updateFrequency;
    }

    // Move the object towards the target at a constant speed
    if (distance > 100.f)
    {
        setPosition(getPosition() + (direction * speed * delta));
    }

    countDown -= delta;
}

void Enemy::bounceBack(float const delta)
{
    if (direction.x == 0 && direction.y == 0)
    {
        return;
    }

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    Vector2f normalized(0, 0);

    if (length != 0)
    {
        normalized.x = direction.x / length;
        normalized.y = direction.y / length;
    }

    // Reverse// Reverse the direction by negating the normalized vector
    normalized.x = -normalized.x;
    normalized.y = -normalized.y;

    immortal = true;
    immortalTime = 0.f;
    bounceStart = getPosition();
    destination = Vector2f{getPosition().x + (normalized.x * 150), getPosition().y + (normalized.y * 150)};
}
