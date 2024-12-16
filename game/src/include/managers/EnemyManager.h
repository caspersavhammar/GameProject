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
    EnemyManager(const Player* player);

    // Destructor
    ~EnemyManager();

    void tick(float delta);

    vector<Enemy*>
        cachedEnemies; // Pool containing a lot of enemies, so the memory doesn't need to be allocated every time.

private:
    // Variables
    const Player* player;           // Reference to the playerManager from which we can the player's position
    vector<Enemy*> activeEnemies{}; // All Enemies that are active in the field

    // Variables related to the countdown
    int maximumAllowedEnemies{};  // How many enemies CAN be active in the field
    float countDown{};            // Count-down timer
    int numberOfEnemiesToSpawn{}; // How many enemies should be spawned at a time
    float timeBetweenSpawn{};     // Which time should the count-down be reset to.

    vector<Vector2f> const spawnPositions{{-64, 64}, {-64, HEIGHT / 2}, {WIDTH + 64, HEIGHT / 2}, {WIDTH / 2, -64},
        {WIDTH / 2, HEIGHT + 64}, {-64, HEIGHT - 64}, {WIDTH + 64, -64},
        {WIDTH, HEIGHT}}; // All possible locations that enemies can be spawned at.

    // Functions:
    Vector2f UpdatePlayerPos();        // Update the point towards which all enemies move at intervals
    void SpawnNewEnemy();              // Retrieve enemy from allBenchedEnemies
    void BenchEnemy(Enemy* deadEnemy); // Put an enemy back in the inactive stack
    Vector2f RandomSpawnPoint();       // Decide where the enemy should be spawned at.
};
