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
    /** @brief Constructor.
     *  @param player A Player * used to to set enemies target pos.
     *  @param gameView The current game view used for enemy spawning.
     */
    EnemyManager(Player* player, const View* gameView);

    /** @brief Destructor. */
    ~EnemyManager();

    /** @brief Custom tick function called from GameState.cc
     *  @param delta Time since last update in seconds.
     */
    void tick(float delta);

    /** @brief Check how many enemies are currently active in the field, used by GameState.cc
     *  @returns Vector with Enemy*.
     */
    vector<Enemy*> getActiveEnemies() const { return activeEnemies; };

private:
    /** @brief Update the point towards which all enemies move at intervals.
     *  @return Vector2f representing the move target.
     */
    Vector2f calculatePlayerPos() const;

    /** @brief Get a random spawn point on one of the 4 sides of the game.
     *  @return Vector2f representing a spawn point.
     */
    Vector2f randomSpawnPoint() const;

    /** @brief Move an Enemy* from "from" to "to". Swapping which list the enemy is stored in.EnemyManager
     *  @details Swap an enmy from active list to benched and vice versa.
     *  @param from Vector to move player from.
     *  @param to Vector to move player to.
     *  @param enemy The enemy in question to move.
     */
    void swapVector(vector<Enemy*>& from, vector<Enemy*>& to, Enemy* enemy);

    /** @brief Spawn a new enemy.
     *  @details Retrieves an enemy from the benched list and reset it and move to active.
     */
    void spawnEnemy();

    /** @brief Bench and emey.
     *  @details Sets the enemy as inactive and moves it to the benched list.
     */
    void benchEnemy(Enemy* enemy);

    void advanceToNextWave();

    /** @brief Player pointer used for move target. */
    Player* player;
    /** @brief Game view used to calculate spawn positions- */
    const View* gameView;

    // Variables related to the countdown
    /* @brief count down timer */
    float countDown{};
    int totalNumberOfEnemiesSpawned{};

    // Functions
    Vector2f getMoveTarget() const; // Update the point towards which all enemies move at intervals
    /* @brief Current number of enemyWave*/
    int wave{};
    int enemiesToSpawn{};
    int enemiesSpawnedInThisWave{};
    int maximumNumberOfAllowedEnemies{};
    int currentNumberOfActiveEnemies{};
    float spawnInterval{};

    /** @brief All Enemies that are active in the field. */
    vector<Enemy*> activeEnemies{};
    /** @brief All Enemies that are inactive and can be activated. */
    vector<Enemy*> cachedEnemies{};
};
