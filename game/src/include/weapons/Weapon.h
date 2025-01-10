#pragma once

#include "managers/CollisionManager.h"
#include "managers/UpdateManager.h"

class Player;

/** @file Weapon.h
 *  @brief Base class for all weapon types.
 */

/** @brief Abstract base class defining common weapon behavior. */
class Weapon
{
public:
    /** @brief Create new weapon instance.
     *  @param cm Reference to collision manager.
     *  @param owner Entity wielding the weapon.
     *  @param cooldown Time between attacks.
     */
    Weapon(CollisionManager const& cm, UpdateManager const& um, const Entity* owner, float cooldown);

    /** @brief Virtual destructor. */
    virtual ~Weapon() = default;

    /** @brief Perform ranged attack.
     *  @param targetPos Position to attack.
     */
    virtual void attack(Vector2f const& targetPos);

    /** @brief Perform melee attack.
     *  @param targetPos Position to attack.
     *  @param rotation Angle of attack.
     */
    virtual void attack(Vector2f const& targetPos, float const rotation);

protected:
    /** @brief Initialize weapon properties. */
    virtual void setup() {};

    /** @brief Check if weapon is on cooldown.
     *  @returns True if weapon cannot attack yet.
     */
    bool onCooldown();

    CollisionManager cm;
    UpdateManager um;
    const Entity* owner{nullptr};

    Clock cooldownClock{};
    float cooldown{};
    float countdown{};
};
