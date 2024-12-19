#pragma once

#include "Common.h"
#include "enemy/MeleeEnemy.h"
#include "enemy/ProjectileEnemy.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"

class EnemyManager
/** @file EnemyManager.h
 *  @brief Manages and processes all Enemies.
 */

/** @brief Manages all Enemies. */
{
public:
    /** @brief Constructor . */
    EnemyManager(Player* player, const View* gameView);

    ~EnemyManager();

    /** @brief: Custom tick function called from GameState.cc
     *  @param delta Time since last update in seconds.
     */
    void tick(float delta);

    /** @brief: Check how many enemies are currently active in the field, used by GameState.cc
     *  @returns vector with Enemy*.
     */
    vector<Enemy*> getActiveEnemies() const { return activeEnemies; };

private:
    // Variables
    Player* player;
    const View* gameView;
    vector<Enemy*> activeEnemies{}; // All Enemies that are active in the field
    vector<Enemy*> cachedEnemies{}; // All Enemies that are inactive and can be activated.

    // Variables related to the countdown
    float countDown{};            // Count-down timer
    int numberOfEnemiesToSpawn{}; // How many enemies should be spawned at a time
    int maximumAllowedEnemies{};  // How many enemies CAN be active in the field
    float timeBetweenSpawn{};     // Which time should the count-down be reset to.
    int totalNumberOfEnemiesSpawned{};

    // Functions
    Vector2f getMoveTarget() const;    // Update the point towards which all enemies move at intervals
    Vector2f randomSpawnPoint() const; // Decide where the enemy should be spawned at.
    void swapVector(vector<Enemy*>& from, vector<Enemy*>& to,
        Enemy* enemy);             // When moving enemy from active to benched and vice versa
    void spawnEnemy();             // Retrieve enemy from allBenchedEnemies-vector
    void benchEnemy(Enemy* enemy); // Put an enemy back in the inactive stack
};
