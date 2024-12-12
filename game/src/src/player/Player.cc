#include "player/Player.h"
#include "managers/CollisionManager.h"
#include "managers/TextureManager.h"
#include "weapons/Bow.h"
#include "weapons/Sword.h"

Player::Player(World* world) : Collider(), world{world}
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
    move(delta);
    direction = Vector2f{};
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

void Player::attack(bool rightHand, Vector2f targetPos)
{
    if (rightHand)
    {
        currentRightHandWeapon->attack(targetPos);
        return;
    }
    currentLeftHandWeapon->attack(targetPos);
}
