#pragma once

#include "weapons/Attack.h"

/** @file Projectile.h
 *  @brief Base class for projectile-type attacks.
 */

/** @brief Abstract base class for moving projectile attacks. */
class Projectile : public Attack
{
public:
    /** @brief Create new projectile attack.
     *  @param startPos Starting position.
     *  @param targetPos Target position.
     *  @param ttl Time to live duration.
     *  @param speed Projectile movement speed.
     *  @param damage Damage amount.
     *  @param owner Entity that fired the projectile.
     */
    Projectile(Vector2f const& startPos, Vector2f const& targetPos, float const ttl, float const speed,
        int const damage, const Entity* owner);

    /** @brief Update projectile position.
     *  @param delta Time since last update.
     */
    bool tick(float delta) override;

private:
    float speed{};
};
