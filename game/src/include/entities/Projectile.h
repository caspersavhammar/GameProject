#pragma once

#include "Entity.h"

/** @file Projectile.h
 *  @brief Entity class representing projectiles fired by players and enemies.
 */

/** @brief Projectile class representing preojectiles fired by players and enemies. */
class Projectile : public Entity
{
public:
    /** @brief Default constructor. */
    Projectile() = default;

    /** @brief Virtual destructor. */
    virtual ~Projectile() = default;

private:
    int damage;
};
