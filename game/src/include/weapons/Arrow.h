#pragma once

#include "managers/AssetManager.h"
#include "weapons/Projectile.h"

/** @file Arrow.h
 *  @brief Projectile weapon that travels in a straight line.
 */

/** @brief Arrow projectile class for ranged combat. */
class Arrow : public Projectile
{
public:
    /** @brief Create new arrow projectile.
     *  @param startPos Starting position.
     *  @param targetPos Target position.
     *  @param owner Entity that fired the arrow.
     *  @param speed Arrow travel speed.
     */
    Arrow(Vector2f const& startPos, Vector2f const& targetPos, const Entity* owner, float const speed);

    /** @brief Handle collision with other entities.
     *  @param other Entity collided with.
     */
    void onCollision(Collider const& other) override;
};
