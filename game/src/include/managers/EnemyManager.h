#pragma once
#include "Common.h"
// #include "enemy/Enemy.h"
#include "enemy/MeleeEnemy.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"

class EnemyManager
{
public:
    // Constructor
    EnemyManager(const Player* player, const View* gameView);

    // Destructor
    ~EnemyManager();

    void tick(float delta);

    vector<Enemy*>
        cachedEnemies; // Pool containing a lot of enemies, so the memory doesn't need to be allocated every time.

private:
    // Variables
    const Player* player; // Reference to the playerManager from which we can the player's position
    const View* gameView;

    // Variables related to the countdown
    int activeEnemies{};           // How many enemies are currently active in the field
    int maximumAllowedEnemies{};   // How many enemies CAN be active in the field
    float countDown{2};            // Count-down timer
    int numberOfEnemiesToSpawn{1}; // How many enemies should be spawned at a time
    float timeBetweenSpawn{};      // Which time should the count-down be reset to.

    // Functions
    Vector2f updatePlayerPos();    // Update the point towards which all enemies move at intervals
    void spawnEnemy();             // Retrieve enemy from allBenchedEnemies
    void benchEnemy(Enemy* enemy); // Put an enemy back in the inactive stack
    Vector2f randomSpawnPoint();   // Decide where the enemy should be spawned at.
};
