#include "enemy/Enemy.h"

Enemy::Enemy(const Player* player) :
    immortal{false}, speed{225.f}, updateFrequency{0.5f}, countDown{0.1f}, immortalDuration{1.f},
    immortalTime{immortalDuration},
    animation{AssetManager::getInstance().getTexture("assets/sprites/MeleeEnemy.png"), sf::Vector2i{4, 4}, 3, 0.10f}
{
    setHitbox(new sf::RectangleShape(Vector2f(20, 20)));
    updateDestination(player->getPosition());
}

void Enemy::draw(RenderWindow* window) const
{
    for (const auto& dmg : damageNumbers)
    {
        window->draw(dmg.text);
    }

    window->draw(*this);
}

void Enemy::onCollision(Collider const& other)
{
    const Attack* attack = dynamic_cast<const Attack*>(&other);

    if (attack)
    {
        if (dynamic_cast<const Player*>(attack->owner) != nullptr && !immortal)
        {
            onAttacked(attack->damage);
            // TODO: Destroy projectile
        }
    }
}

void Enemy::onAttacked(int const damage)
{
    currentHP -= damage;
    addDamageNumber(currentHP);

    // Enemy death, bool is checked by EnemyManager, health is reset.
    // Clear vector of damage numbers
    if (currentHP <= 0)
    {
        // Damage UI
        damageNumbers.clear();
        currentHP = maxHP;
        setPosition(0, 0);
        countDown = 0.5f;
        immortal = false;
        distanceFromPlayer = 800;
        activeInTheField = false;
        return;
    }

    // Calculate Enemy Dash Back Trajectory when hit by Attack.
    if (direction.x == 0 && direction.y == 0)
        return;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    Vector2f normalized{0, 0};

    if (length != 0)
    {
        normalized.x = direction.x / length;
        normalized.y = direction.y / length;
    }

    immortal = true;
    immortalTime = 0;
    destination = Vector2f{getPosition().x + (-normalized.x * 100), getPosition().y + (-normalized.y * 100)};
}

void Enemy::addDamageNumber(int const damage)
{
    DamageNumber numb;

    numb.text.setFont(AssetManager::getInstance().getFont("assets/pixel.ttf"));
    numb.text.setString(std::to_string(damage));
    numb.text.setCharacterSize(30);
    numb.text.setFillColor(Color::White);

    numb.lifetime = 1.5f;
    numb.offset = Vector2f(0, -20);
    numb.text.setPosition(getPosition() + numb.offset);

    damageNumbers.push_back(numb);
}

void Enemy::tick(float const delta, Vector2f const& playerPos)
{
    // Update the targetPos at predetermined intervals, rather than every frame
    countDown -= delta;

    // Damage UI
    for (auto it = damageNumbers.begin(); it != damageNumbers.end();)
    {
        it->lifetime -= delta;
        it->offset.y -= 50.0f * delta;
        it->text.setPosition(getPosition() + it->offset);

        if (it->lifetime <= 0)
            it = damageNumbers.erase(it);
        else
            ++it;
    }

    if (immortal)
    {
        immortalTime += delta;
        dashTick();
        return;
    }
    else
    {
        // Update destination and distanceFromPlayer based onplayer's position
        if (countDown <= 0)
            updateDestination(playerPos);

        if (distanceFromPlayer > distanceFromPlayerToAct)
        {
            move(delta, playerPos);
        }
        else
        {
            playerWithinReach(playerPos, delta);
        }
    }
    animation.update(1, 0, delta);
    setTextureRect(animation.imgIndex);
}

bool Enemy::canMove(Vector2f const& dest)
{
    // To be used with path-finding.
    // Not yet implemented
    (void)dest;
    return true;
}

void Enemy::move(float const delta, Vector2f const& playerPos)
{
    // ta bort när du använder playerPos.
    (void)playerPos;
    if (canMove(getPosition() + (direction * speed * delta)))
        setPosition(getPosition() + (direction * speed * delta));
}

void Enemy::dashTick()
{
    // Check whether the bounce is over
    if (immortalTime >= immortalDuration)
    {
        immortalTime = 0;
        immortal = false;
        return;
    }

    float easedX = easeOutExpo(immortalTime * 2, getPosition().x, destination.x, immortalDuration);
    float easedY = easeOutExpo(immortalTime * 2, getPosition().y, destination.y, immortalDuration);
    Vector2f easedPosition{easedX, easedY};

    setPosition(easedPosition);
}

void Enemy::updateDestination(Vector2f const& newPos)
{
    if (newPos.x == destination.x && newPos.y == destination.y)
    {
        return;
    }

    direction = newPos - getPosition();

    distanceFromPlayer = std::sqrt((newPos.x - getPosition().x) * (newPos.x - getPosition().x) +
                                   (newPos.y - getPosition().y) * (newPos.y - getPosition().y));

    // Normalize the target vector
    if ((direction.x != 0 || direction.y != 0))
    {
        float length = std::sqrt((direction.x * direction.x) + (direction.y * direction.y));
        direction /= length;
    }

    // Reset the timer, shorter intervals if enemy is closer to player
    countDown = (distanceFromPlayer < 50) ? updateFrequency * 0.5f : updateFrequency;
}

void Enemy::playerWithinReach(Vector2f const& playerPos, float const delta)
{
    (void)playerPos;
    (void)delta;
    return;
}
