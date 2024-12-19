#include "enemy/Enemy.h"

Enemy::Enemy(const Player* player) :
    speed{200.f}, updateFrequency{0.5f}, countDown{0.1f}, immortal{false}, immortalDuration{1.f},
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
    addDamageNumber(currentHP);

    // Enemy death, bool is checked by EnemyManager, health is reset.
    // Clear vector of damage numbers
    if (currentHP <= 0)
    {
        damageNumbers.clear();
        activeInTheField = false;
        currentHP = maxHP;
        return;
    }

    // Calculate Enemy Bounce Back Trajectory.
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
        immortalTime -= delta;
        bounceBackTick(delta);
    }
    else
    {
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

bool Enemy::canMove(Vector2f const dest)
{
    // ta bort när du använder dest.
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

void Enemy::bounceBackTick(float const delta)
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

void Enemy::updateDestination(Vector2f const newPos)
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

    // Reset the timer
    countDown = updateFrequency;
}

void Enemy::playerWithinReach(Vector2f const& playerPos, float const delta)
{
    (void)playerPos;
    (void)delta;
    return;
}
