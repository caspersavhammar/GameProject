#pragma once

#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Arrow.h"
#include "weapons/Weapon.h"

/** @file Bow.h
 *  @brief Ranged weapon that fires arrows.
 */

/** @brief Bow weapon class for ranged combat. */
class Bow : public Weapon
{
public:
    /** @brief Create new bow weapon.
     *  @param cm Reference to collision manager.
     *  @param owner Entity wielding the bow.
     */
    Bow(CollisionManager const& cm, const Entity* owner);

    /** @brief Default destructor. */
    ~Bow() = default;

    /** @brief Fire an arrow at target position.
     *  @param targetPos Position to fire at.
     */
    void attack(Vector2f const& targetPos) override;
};
