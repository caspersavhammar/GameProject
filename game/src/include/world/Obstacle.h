#pragma once

#include "entities/Collider.h"
#include "managers/CollisionManager.h"

/** @file Obstacle.h
 *  @brief Base class for static world obstacles.
 */

class Player;

/** @brief Abstract base class for collidable world objects. */
class Obstacle : public Collider
{
public:
    /** @brief New constructor for Obstacle. Set type. */
    Obstacle(bool blocking = true, bool damage = false);

    /** @brief Handle collision with other entities.
     *  @param other Entity collided with.
     */
    void onCollision(Collider& other) override;

    /** @brief Update obstacle state.
     *  @param delta Time since last update.
     */

private:
    bool blocking;
    bool damage;
    bool tick(float delta) override
    {
        (void)delta;
        return true;
    };
};
