#pragma once

#include "Functions.h"
#include "enemy/Enemy.h"

class MeleeEnemy : public Enemy
/** @file MeleeEnemy.h
 *  @brief Melee Enemy character class.
 */

/** @brief Melee Enemy class. */
{
public:
    /** @brief Constructor.
     * @param Player A Player* to be used for tracking the player.
     */
    MeleeEnemy(const Player* player);

private:
    /** @brief What should the enemy do when player is within reach?
     *  @param playerPos Vector2f player position.
     */
    void playerWithinReach(Vector2f const& playerPos) override;
};
