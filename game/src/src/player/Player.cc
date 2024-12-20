#include "player/Player.h"

Player::Player(World* world) :
    Collider(), world{world},
    animation{AssetManager::getInstance().getTexture("assets/sprites/Player2.png"), sf::Vector2i{9, 6}, 3, 0.15f},
    dashCoolDown{2.f}
{
    maxHP = 100;
    currentHP = 100;
    setTexture(AssetManager::getInstance().getTexture("assets/sprites/Player2.png"));
    setTextureRect(animation.imgIndex);
    setPosition(world->getSpawnPoint());
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().width);

    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    setHitbox(new sf::RectangleShape(Vector2f(7, 15)));
    CollisionManager cm = CollisionManager::getInstance();

    currentRightHandWeapon = new Sword(cm, this);
    currentLeftHandWeapon = new Bow{cm, this};
}

Player::~Player()
{
    delete currentRightHandWeapon;
    delete currentLeftHandWeapon;
}

void Player::die()
{
    isDead = true;
}

void Player::tick(float delta)
{
    if (currentHP <= 0)
    {
        die();
    }

    if (dashing)
    {
        dashTime += delta;

        if (dashTime >= (dashDuration * 0.5))
        {
            dashTime = dashDuration;
            dashing = false;
            dashCoolDown = 1.f;
        }

        float easedX = easeOutExpo(dashTime, dashStart.x, dashTarget.x, dashDuration);
        float easedY = easeOutExpo(dashTime, dashStart.y, dashTarget.y, dashDuration);
        Vector2f easedPosition{easedX, easedY};

        if (canMove(easedPosition))
            setPosition(easedPosition);
    }
    else
    {
        if (dashCoolDown >= 0)
            dashCoolDown -= delta;

        animate(delta);
        setTextureRect(animation.imgIndex);

        move(delta);

        // Reset direction at the end of every frame so that the player doesn't keep moving in eternity.
        direction = Vector2f{};
    }
}

void Player::setDirection(Vector2f const& newDirection)
{
    mostRecentDirection = newDirection;
    direction = newDirection;
}

// Triggered by GameState when dash-btn is pressed
void Player::dash(int dashLength)
{
    if ((direction.x == 0 && direction.y == 0) || dashCoolDown > 0)
    {
        return;
    }

    if (dashing == false)
    {
        float length = std::sqrt(getDirection().x * getDirection().x + getDirection().y * getDirection().y);

        Vector2f normalized(0, 0);

        if (length != 0)
        {
            normalized.x = getDirection().x / length;
            normalized.y = getDirection().y / length;
        }

        dashing = true;
        dashTime = 0.f;
        dashStart = getPosition();
        dashTarget =
            Vector2f{getPosition().x + (normalized.x * dashLength), getPosition().y + (normalized.y * dashLength)};
    }
}

void Player::upgradeSpeed()
{
    speed *= 1.1f;
    if (speed >= 450)
        speed = 450;
    return;
}

void Player::upgradeMaxHP()
{
    if (maxHP <= 200)
    {
        maxHP = (maxHP * 1.10);
    }
    return;
}

void Player::upgradeHP(int const val)
{
    currentHP += val;
    if (currentHP >= maxHP)
        currentHP = maxHP;
    return;
}

bool Player::canMove(Vector2f newPos)
{
    if (blockedDirection.x != 0 && blockedDirection.x == getDirection().x)
        return false;

    if (blockedDirection.y != 0 && blockedDirection.y == getDirection().y)
        return false;

    if (!(newPos.x > 0 && newPos.x < world->getWidth() && newPos.y > 0 && newPos.y < world->getHeight()))
        return false;

    blockedDirection = Vector2f(0, 0);
    return true;
}

void Player::move(float delta)
{
    if (direction.x == 0 && direction.y == 0)
        return;

    // Both blockeddirection have a value AND direction x XOR direction y is zero
    //  This helps against getting stuck while walking diagonally into a wall
    if (((blockedDirection.x != 0) && (blockedDirection.y != 0)) && ((direction.x != 0) != (direction.y != 0)))
    {
        blockedDirection.x = direction.y;
        blockedDirection.y = direction.x;
    }
    float length{std::sqrt(direction.x * direction.x + direction.y * direction.y)};

    if (length != 0)
    {
        direction.x /= length;
        direction.y /= length;
    }

    float x{direction.x * speed * delta};
    float y{direction.y * speed * delta};
    Vector2f newPos{getPosition() + Vector2f(x, y)};

    if (canMove(newPos))
        setPosition(newPos);
}

void Player::attack(bool rightHand, Vector2f targetPos)
{
    // When the player uses melee
    if (rightHand)
    {
        currentRightHandWeapon->attack(
            targetPos, std::atan2(mostRecentDirection.y, mostRecentDirection.x) * (180.0f / 3.14159265f) + 90);
        return;
    }

    // When the player shoots
    currentLeftHandWeapon->attack(targetPos);
}

void Player::animate(float delta)
{
    bool updatedDirection{};
    if (preAnimateDirection != direction && direction != Vector2f{0, 0})
    {
        updatedDirection = true;
        preAnimateDirection = direction;
    }

    // Up
    if (direction == Vector2f{0, -1})
        animation.update(3, 0, delta, updatedDirection);
    // Up Left
    if (direction == Vector2f{-1, -1})
        animation.update(0, 0, delta, updatedDirection);
    // Up Right
    if (direction == Vector2f{1, -1})
        animation.update(6, 0, delta, updatedDirection);
    // Right
    if (direction == Vector2f{1, 0})
        animation.update(6, 2, delta, updatedDirection);
    // Left
    if (direction == Vector2f{-1, 0})
        animation.update(0, 2, delta, updatedDirection);
    // Down
    if (direction == Vector2f{0, 1})
        animation.update(3, 4, delta, updatedDirection);
    // Down Left
    if (direction == Vector2f{-1, 1})
        animation.update(0, 4, delta, updatedDirection);
    // Down Right
    if (direction == Vector2f{1, 1})
        animation.update(6, 4, delta, updatedDirection);
}

void Player::onCollision(Collider const& other)
{
    if (dynamic_cast<const Obstacle*>(&other) != nullptr)
    {
        Vector2f deltapos{getPosition() - other.getPosition()};

        blockedDirection.x = getDirection().x;
        blockedDirection.y = getDirection().y;

        setPosition(getPosition() - (getDirection() * 6.f));
    }

    if (const Enemy* enemy = dynamic_cast<const Enemy*>(&other);
        enemy != nullptr && canTakeDamage() && !enemy->immortal)
    {
        takeDamage(10);
        return;
    }

    if (const Arrow* collidingProjectile = dynamic_cast<const Arrow*>(&other);
        collidingProjectile && collidingProjectile->owner != this && canTakeDamage())
    {
        takeDamage(collidingProjectile->damage);
        return;
    }
}

FloatRect Player::getHitbox() const
{
    float width{hitbox->getLocalBounds().width};
    float height{hitbox->getLocalBounds().height};
    return FloatRect(getPosition().x - (width / 2), getPosition().y, width, height);
}

bool Player::canTakeDamage()
{
    if (damageClock.getElapsedTime() > sf::milliseconds(1000))
    {
        damageClock.restart();
        return true;
    }
    return false;
}

void Player::takeDamage(int amount)
{
    if (NO_DAMAGE)
    {
        return;
    }

    currentHP -= amount;
}

void Player::addXP(int amount)
{
    XP += amount;
}

void Player::resetXP()
{
    XP = 0;
}

int Player::XP{};
