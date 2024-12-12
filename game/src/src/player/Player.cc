#include "player/Player.h"
#include "ease.h"
#include "managers/CollisionManager.h"
#include "managers/TextureManager.h"
#include "weapons/Bow.h"
#include "weapons/Sword.h"

Player::Player(World* world) : Collider(), world{world}, dashing{false}, dashDuration{0.6}
{
    maxHP = 100;
    currentHP = 100;
    setTexture(TextureManager::getInstance().getTexture("assets/player.png"));
    setPosition(Vector2f{WIDTH / 2.0, HEIGHT / 2.0});
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);

    CollisionManager cm = CollisionManager::getInstance();

    currentRightHandWeapon = new Sword(cm, this);

    currentLeftHandWeapon = new Bow{cm, this};
}

Player::~Player() {}

void Player::tick(float delta)
{
    if (dashing)
    {
        dashTime += delta;

        if (dashTime >= (dashDuration * 0.5))
        {
            dashTime = dashDuration;
            dashing = false;
        }

        float easedX = easeOutExpo(dashTime, dashStart.x, dashTarget.x, dashDuration);
        float easedY = easeOutExpo(dashTime, dashStart.y, dashTarget.y, dashDuration);
        Vector2f easedPosition{easedX, easedY};

        if (canMove(easedPosition))
            setPosition(easedPosition);
    }
    else
    {
        move(delta);
        // Reset direction at the end of every frame so that the player doesn't keep moving in eternity.
        direction = Vector2f{};
    }
}

void Player::on_collision(Collider const& other) {}

void Player::setDirection(Vector2f const& newDirection)
{
    direction = newDirection;
}

void Player::upgradeSpeed()
{
    if (speed <= maxSpeed)
        speed *= 1.05;
    std::cout << speed << std::endl;
    return;
}

void Player::upgradeMaxHP()
{
    if (maxHP <= 200)
    {
        maxHP = (maxHP * 105) / 100;
    }
    currentHP = maxHP;
    std::cout << maxHP << std::endl;
    return;
}

bool Player::canMove(Vector2f newPos)
{
    return newPos.x > 0 && newPos.x < world->getWidth() && newPos.y > 0 && newPos.y < world->getHeight();
}

void Player::move(float delta)
{
    if (direction.x == 0 && direction.y == 0)
        return;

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

// Triggered by GameState when dash-btn is pressed
void Player::dash()
{
    if (direction.x == 0 && direction.y == 0)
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
        dashTarget = Vector2f{getPosition().x + (normalized.x * 250), getPosition().y + (normalized.y * 250)};
    }
}

void Player::attack(bool rightHand, Vector2f targetPos)
{
    if (rightHand)
    {
        currentRightHandWeapon->attack(targetPos);
        return;
    }
    currentLeftHandWeapon->attack(targetPos);
}
