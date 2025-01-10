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
    void onCollision(const Collider& other) override;

    /** @brief Update obstacle state.
     *  @param delta Time since last update.
     */
    void tick(float delta) override { (void)delta; };

private:
    bool blocking;
    bool damage;
};
