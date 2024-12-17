#include "enemy/Enemy.h"

Enemy::Enemy(const Player* player) :
    speed{300.f}, updateFrequency{0.5f}, countDown{0}, immortal{false}, immortalDuration{1.f},
    immortalTime{immortalDuration}
{
    updateDestination(player->getPosition());
}

void Enemy::on_collision(Collider const& other)
{
    const Attack* attack = dynamic_cast<const Attack*>(&other);

    if (attack)
    {
        const Player* player = dynamic_cast<const Player*>(attack->owner);

        if (player && !immortal)
        {
            onAttacked(attack->damage);
        }
    }
}

void Enemy::onAttacked(int const damage)
{
    currentHP -= damage;

    // Enemy death, bool is checked by EnemyManager, health is reset.
    if (currentHP <= 0)
    {
        activeInTheField = false;
        currentHP = maxHP;
        return;
    }

    // Calculate Enemy Bounce Back Trajectory.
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
    (void)delta;
    if (direction.x == 0 && direction.y == 0)
        return;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    Vector2f normalized(0, 0);

    if (length != 0)
    {
        normalized.x = direction.x / length;
        normalized.y = direction.y / length;
    }

    // Reverse the direction by negating the normalized vector
    normalized.x = -normalized.x;
    normalized.y = -normalized.y;

    // cout << "Enemy hit by projectile when not immortal. Immortal is currently: " << immortal << endl;

    immortal = true;
    immortalTime = 0.f;
    destination = Vector2f{getPosition().x + (normalized.x * 250), getPosition().y + (normalized.y * 250)};
    // bounceStart = getPosition();

    // cout << "Immortal is now: " << immortal << endl;
}

void Enemy::tick(float delta, Vector2f const& playerPos)
{
    // Update the targetPos at predetermined intervals, rather than every frame
    countDown -= delta;

    if (immortal)
    {
        immortalTime -= delta;
        bounceBackTick(delta);
    }
    else
    {
        if (countDown <= 0)
            updateDestination(playerPos);

        if (distanceFromPlayer > distanceFromPlayerToAct)
        {
            move(delta);
        }
        else
        {
            playerWithinReach(playerPos);
        }
    }
}

bool Enemy::canMove(Vector2f dest)
{
    return true;
}

void Enemy::move(float delta)
{
    if (canMove(getPosition() + (direction * speed * delta)))
        setPosition(getPosition() + (direction * speed * delta));
}

void Enemy::bounceBackTick(float delta)
{
    // Check whether the bounce is over
    if (immortalTime <= 0)
    {
        immortalTime = immortalDuration;
        immortal = false;
        return;
    }

    immortalTime += delta;
    float easedX = easeOutExpo(immortalTime, getPosition().x, getPosition().x, immortalDuration);
    float easedY = easeOutExpo(immortalTime, getPosition().y, getPosition().y, immortalDuration);
    Vector2f easedPosition{easedX, easedY};

    setPosition(easedPosition);
}

void Enemy::updateDestination(Vector2f newPos)
{
    if (newPos == destination)
    {
        return;
    }

    direction = newPos - getPosition();

    distanceFromPlayer = std::sqrt((newPos.x - getPosition().x) * (newPos.x - getPosition().x) +
                                   (newPos.y - getPosition().y) * (newPos.y - getPosition().y));

    // Normalize the target vector
    if ((direction.x != 0 || direction.y != 0))
    {
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        direction /= length;
    }

    // Reset the timer
    countDown = updateFrequency;
}

void Enemy::playerWithinReach(Vector2f const& playrPos)
{
    return;
}
