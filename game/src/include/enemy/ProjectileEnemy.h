#pragma once

#include "enemy/Enemy.h"
#include "weapons/Bow.h"

class ProjectileEnemy : public Enemy
/** @file ProjectileEnemy.h
 *  @brief Projectile Enemy character class.
 */

/** @brief Projectile Enemy class. */
{
public:
    /** @brief Constructor.
     * @param Player A Player* to be used for tracking the player.
     */
    ProjectileEnemy(const Player* player);

    /** @brief Destructor. */
    ~ProjectileEnemy();

    /** @brief Custom move function, moving towards the player's location.
     *  @param delta Time since last update in seconds.
     *  @param playerPos Vector2f player position.
     */
    void move(float delta, Vector2f const& playerPos);

    Bow* bow;

private:
    /** @brief What should the enemy do when player is within reach?
     *  @param playerPos Vector2f player position.
     */
    void playerWithinReach(Vector2f const& playerPos) override;
};
