#pragma once

#include "entities/Entity.h"
#include "interfaces/tickable.h"
#include "managers/AssetManager.h"

/** @file Collider.h
 *  @brief Base class for all game entities with a collider.
 */

/** @brief Base class for all game entities with colliders. */
class Collider : public Entity, public Tickable
{
public:
    /** @brief Constructor using Entitys constructor. */
    using Entity::Entity;

    /** @brief Handle collision with other entities.
     *  @param other Entity the player collided with.
     */
    virtual void onCollision(Collider& other) = 0;

    /** @brief Update player state.
     *  @param delta Time since last update in seconds.
     */
    virtual bool tick(float delta) = 0;
};
