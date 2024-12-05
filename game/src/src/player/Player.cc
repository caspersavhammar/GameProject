#include "player/Player.h"

Vector2<float> Player::GetPlayerPos() const
{
    return pos;
}

Vector2<float> Player::GetPlayerDir() const
{
    return direction;
}

bool Player::canMove(Vector2<float> newPos)
{
    float delta = 0.016667;

    if (newPos.x < 0 || newPos.x > WIDTH || newPos.x < 0 || newPos.y > HEIGHT)
    {
        return false;
    }

    return true;
}

void Player::move(Vector2<float> newPos)
{
    // TODO: använd delta från tick() istället.
    float delta{0.01666};

    if (canMove(newPos))
    {
        pos.x += direction.x * speed * delta;
        pos.y += direction.y * speed * delta;
    }
}

void Player::receiveInput(Vector2<int> const& dir = Vector2<int>(0, 0), bool const& atkBtnPressed = false,
    bool const& shootBtnPressed = false, bool const& pauseBtnPressed = false)
{
    if (dir.x != 0 || dir.y != 0)
    {
        direction.x = dir.x;
        direction.y = dir.y;
        move(direction);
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
