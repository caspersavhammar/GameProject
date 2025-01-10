#pragma once

#include "Functions.h"
#include "enemy/Enemy.h"

/** @file MeleeEnemy.h
 *  @brief Melee Enemy character class.
 */

/** @brief Melee Enemy class. */
class MeleeEnemy : public Enemy
{
public:
    /** @brief Constructor.
     *  @param player A Player* to be used for tracking the player.
     */
    MeleeEnemy(const Player* player);
    ~MeleeEnemy();

private:
    /** @brief What should the enemy do when player is within reach?
     *  @param playerPos Vector2f player position.
     */
    void playerWithinReach(Vector2f const& playerPos, float const delta) override;
};
