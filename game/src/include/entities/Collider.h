#pragma once
#include "entities/Entity.h"
#include <SFML/Graphics/Shape.hpp>

#include "entities/Entity.h"
#include "managers/AssetManager.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

/** @file Collider.h
 *  @brief Base class for all game entities with a collider.
 */

/** @brief Base class for all game entities with colliders. */
class Collider : public Entity
{
public:
    /** @brief Constructor using Entitys constructor. */
    ~Collider();

    /** @brief Handle collision with other entities.
     *  @param other Entity the player collided with.
     */
    virtual void onCollision(Collider const& other) = 0;

    /** @brief Update player state.
     *  @param delta Time since last update in seconds.
     */
    virtual void tick(float delta) = 0;

    virtual sf::FloatRect getHitbox() const;
    virtual void setHitbox(sf::Shape*);

private:
    sf::Shape* hitbox{};
};
