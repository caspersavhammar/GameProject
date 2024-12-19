#pragma once

#include "entities/Collider.h"
#include "managers/CollisionManager.h"

/** @file Attack.h
 *  @brief Base class for all weapon attack types.
 */

/** @brief Abstract base class defining common attack behavior. */
class Attack : public Collider
{
public:
    /** @brief Create new attack instance.
     *  @param startPos Starting position.
     *  @param targetPos Target position.
     *  @param ttl Time to live duration.
     *  @param speed Attack movement speed.
     *  @param damage Damage amount.
     *  @param owner Entity that created the attack.
     */
    Attack(Vector2f const& startPos, Vector2f const& targetPos, float const ttl, float const speed, int const damage,
        const Entity* owner);

    /** @brief Viritual destructor. */
    virtual ~Attack() = default;

    /** @brief Update attack state.
     *  @param delta Time since last update.
     */
    virtual void tick(float const delta) override;

    /** @brief Mark attack for destruction. */
    void destroy();

    int damage{};
    const Entity* owner;

protected:
    float ttl{};          // Time to live
    float speed{};        // Movement speed
    Vector2f targetPos{}; // Target position
    Vector2f direction{}; // Movement direction
};
