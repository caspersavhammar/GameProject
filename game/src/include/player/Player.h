#pragma once

#include "Common.h"
#include "entities/Entity.h"
#include "managers/TextureManager.h"

/** @file Player.h
 *  @brief Main player character class.
 */

/** @brief Main player character class. */
class Player : public Entity
{
public:
    /** @brief Constructor initializing player attributes and sprite. */
    Player();

    /** @brief Destructor. */
    ~Player();

    /** @brief Update player state.
     *  @param delta Time since last update in seconds.
     */
    void tick(float delta);

    /** @brief Handle collision with other entities.
     *  @param other Entity the player collided with.
     */
    void on_collision(Entity& other) override;

    /** @brief Set player movement direction.
     *  @param direction New movement direction vector.
     */
    void setDirection(Vector2f const& direction);

    /** @brief Increase player movement speed. */
    void upgradeSpeed();

    /** @brief Increase player maximum health. */
    void upgradeMaxHP();

    /** @brief Get current movement direction.
     *  @returns Current direction vector.
     */
    Vector2f getDirection() const { return direction; };

    /**/
    void dash(Vector2f target);

private:
    /** @brief Check if player can move to new position.
     *  @param newPos Position to check.
     *  @returns True if movement is valid.
     */
    bool canMove(Vector2f newPos);

    /** @brief Move player based on current direction.
     *  @param delta Time since last update in seconds.
     */
    void move(float delta);

    Vector2f direction{0.0f, 0.0f};
    float speed{500.0f};
    float maxSpeed{800.0f};

    // Dash
    bool dashing;
    float dashTime;
    float dashDuration;
    Vector2f dashStart;
    Vector2f dashTarget;
};
