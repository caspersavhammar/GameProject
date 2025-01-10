#include "world/Obstacle.h"
#include "player/Player.h"

Obstacle::Obstacle(bool blocking, bool damage) : Collider(), blocking{blocking}, damage{damage} {}

void Obstacle::onCollision(const Collider& other)
{
    const Player* player{dynamic_cast<const Player*>(&other)};

    if (player and blocking)
    {
        Vector2f playerPos{player->getPosition()};
        Vector2f playerDir{player->getDirection()};
        Vector2f blockDir{0, 0};

        // Calculate the difference between player and obstacle
        float dx{getPosition().x - playerPos.x};
        float dy{getPosition().y - playerPos.y};

        // Primary collision direction
        if (std::abs(dx) > std::abs(dy))
        {
            // Normalize direction
            blockDir.x = (dx > 0) ? 1 : -1;
            // Allow movement if player is not moveing in this direction
            if (playerDir.x == 0)
                blockDir.x = 0;

            // Nudge back on X axis
            playerPos.x -= (dx > 0) ? 1.0f : -1.0f;
        }
        else
        {
            // Normalize direction
            blockDir.y = (dy > 0) ? 1 : -1;
            // Allow movement if player is not moveing in this direction.
            if (playerDir.y == 0)
                blockDir.y = 0;

            // Nudge back on Y axis
            playerPos.y -= (dy > 0) ? 1.0f : -1.0f;
        }

        const_cast<Player*>(player)->setPosition(playerPos);
        const_cast<Player*>(player)->setBlockDirection(blockDir);
    }

    if (player and damage)
    {
        if (const_cast<Player*>(player)->canTakeDamage())
            const_cast<Player*>(player)->takeDamage(1);
    }
}
