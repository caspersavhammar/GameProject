#pragma once

#include "Common.h"
#include "managers/AssetManager.h"
#include "weapons/Attack.h"

/** @file Slash.h
 *  @brief Melee attack that deals damage in an arc.
 */

/** @brief Slash attack class for melee combat. */
class Slash : public Attack
{
public:
    /** @brief Create new slash attack.
     *  @param startPos Starting position.
     *  @param targetPos Target position.
     *  @param rotation Angle of the slash in degrees.
     *  @param player Entity performing the slash.
     */
    Slash(Vector2f const& startPos, Vector2f const& targetPos, float const rotation, const Entity* player);

    /** @brief Handle collision with other entities.
     *  @param other Entity collided with.
     */
    void onCollision(Collider const& other) override;
};
