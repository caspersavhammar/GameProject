#include "player/Player.h"

Player::Player() :
    Entity(),
    animation{TextureManager::getInstance().getTexture("assets/sprites/Player.png"), sf::Vector2i{24, 7}, 6, 0.2f}
{
    maxHP = 100;
    currentHP = 100;
    setTexture(TextureManager::getInstance().getTexture("assets/sprites/Player.png"));
    setTextureRect(animation.imgIndex);
    setPosition(Vector2f{WIDTH / 2, HEIGHT / 2});
    // setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setScale(TILE / getLocalBounds().width * 4, TILE / getLocalBounds().height * 4);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
}

Player::~Player() {}

void Player::tick(float delta)
{
    // Movement animation
    // Up
    if (direction == Vector2f{0, -1})
        animation.update(2, 1, delta);
    // Down
    if (direction == Vector2f{0, 1})
        animation.update(2, 3, delta);
    // Right
    if (direction == Vector2f{1, 0})
        animation.update(2, 0, delta);
    // Left
    if (direction == Vector2f{-1, 0})
        animation.update(2, 2, delta);

    setTextureRect(animation.imgIndex);
    move(delta);
    direction = Vector2f{};
}

void Player::on_collision(Entity& other) {}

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
    return newPos.x > 0 && newPos.x < WIDTH && newPos.y > 0 && newPos.y < HEIGHT;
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
