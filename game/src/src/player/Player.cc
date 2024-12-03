#include "player/Player.h"

Vector2<float> Player::GetPlayerPos() const
{
    return playerPos;
}

Vector2<float> Player::GetPlayerDir() const
{
    return playerDir;
}

void Player::move() {}
