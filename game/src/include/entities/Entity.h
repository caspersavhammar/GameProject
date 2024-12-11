#pragma once
#include "Common.h"

/** @file Entity.h
 *  @brief Base class for all game entities with position and health attributes.
 */

/** @brief Base class for all game entities.  */
class Entity : public Sprite
{
public:
    /** @brief Default constructor. */
    Entity() = default;

    /** @brief Constructor with position.
     *  @param pos Initial position vector.
     */
    Entity(Vector2i pos);

    /** @brief Destructor. */
    ~Entity() = default;

    /** @brief Get current health points.
     *  @returns Current HP value.
     */
    int getHP() const { return currentHP; }

    /** @brief Get maximum health points.
     *  @returns Maximum HP value.
     */
    int getMaxHP() const { return maxHP; }

    /** @brief Handle collision with another entity.
     *  @param other Entity this entity collided with.
     */
    virtual void on_collision(Entity& other) = 0;

protected:
    int maxHP;
    int currentHP;
};
