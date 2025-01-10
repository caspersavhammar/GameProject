#pragma once

#include "entities/Collider.h"
#include "managers/CollisionManager.h"

/** @file Obstacle.h
 *  @brief Base class for static world obstacles.
 */

/** @brief Abstract base class for collidable world objects. */
class Obstacle : public Collider
{
public:
    /** @brief Inherit constructor from Collider. */
    using Collider::Collider;

    /** @brief Handle collision with other entities.
     *  @param other Entity collided with.
     */
    void onCollision(Collider& other) override { (void)other; };

    /** @brief Update obstacle state.
     *  @param delta Time since last update.
     */
    bool tick(float delta) override
    {
        (void)delta;
        return true;
    };
};
