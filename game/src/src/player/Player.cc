#include "player/Player.h"
#include <SFML/System/Vector2.hpp>

Vector2f Player::getPlayerPos() const
{
    // return pos;
    return Vector2f{};
}

Vector2f Player::getPlayerDir() const
{
    return direction;
}

bool Player::canMove(Vector2f newPos)
{
    if (newPos.x < 0 || newPos.x > WIDTH || newPos.x < 0 || newPos.y > HEIGHT)
    {
        return false;
    }

    return true;
}

void Player::move(Vector2f newPos, float delta)
{
    if (canMove(newPos))
    {
        // pos.x += direction.x * speed * delta;
        // pos.y += direction.y * speed * delta;
    }
}

void Player::tick(float delta)
{
    receiveInput();
    // move(direction, delta);
}

void Player::receiveInput(
    Vector2f const& dir, bool const& atkBtnPressed, bool const& shootBtnPressed, bool const& pauseBtnPressed)
{
    if (dir.x != 0 || dir.y != 0)
    {
        direction.x = dir.x;
        direction.y = dir.y;
    }

    if (atkBtnPressed)
    {
        // Atk
    }

    if (shootBtnPressed)
    {
        // Shoot
    }

    if (pauseBtnPressed)
    {
        // Pause the game
    }
}

void Player::on_collision(Entity& other) {}
