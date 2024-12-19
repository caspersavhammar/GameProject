#pragma once
#include "entities/Entity.h"
#include <SFML/Graphics/Shape.hpp>

#include "entities/Entity.h"
#include "managers/AssetManager.h"

/** @file Collider.h
 *  @brief Base class for all game entities with a collider.
 */

/** @brief Base class for all game entities with colliders. */
class Collider : public Entity
{
public:
    /** @brief Constructor using Entitys constructor. */
    using Entity::Entity;
    ~Collider();

    /** @brief Handle collision with other entities.
     *  @param other Entity the player collided with.
     */
    virtual void onCollision(Collider const& other) = 0;

    /** @brief Update player state.
     *  @param delta Time since last update in seconds.
     */
    virtual void tick(float delta) = 0;

    virtual const sf::Shape* getHitbox() const;
    virtual void setHitbox(const sf::Shape*);

private:
    const sf::Shape* hitbox{};
};
