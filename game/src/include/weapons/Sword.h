#pragma once

#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Slash.h"
#include "weapons/Weapon.h"

/** @file Sword.h
 *  @brief Melee weapon that performs slash attacks.
 */

/** @brief Sword weapon class for melee combat. */
class Sword : public Weapon
{
public:
    /** @brief Create new sword weapon.
     *  @param cm Reference to collision manager.
     *  @param owner Entity wielding the sword.
     */
    Sword(CollisionManager const& cm, const Entity* owner);

    /** @brief Default destructor. */
    ~Sword() = default;

    /** @brief Perform a slash attack.
     *  @param targetPos Position to attack.
     *  @param rotation Angle of the slash.
     */
    void attack(Vector2f const& targetPos, float const rotation) override;

private:
    /** @brief Initialize sword properties. */
    void setup() override;
};
