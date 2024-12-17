#pragma once
#include "Common.h"
#include "enemy/MeleeEnemy.h"
#include "enemy/ProjectileEnemy.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"

class EnemyManager
{
public:
    EnemyManager(const Player* player, const View* gameView);
    ~EnemyManager();

    void tick(float delta);
    vector<Enemy*> getActiveEnemies() const { return activeEnemies; };

private:
    // Variables
    const Player* player;
    const View* gameView;
    vector<Enemy*> activeEnemies{}; // All Enemies that are active in the field
    vector<Enemy*> cachedEnemies{}; // All Enemies that are inactive and can be activated.

    // Variables related to the countdown
    int maximumAllowedEnemies{};  // How many enemies CAN be active in the field
    float countDown{};            // Count-down timer
    int numberOfEnemiesToSpawn{}; // How many enemies should be spawned at a time
    float timeBetweenSpawn{};     // Which time should the count-down be reset to.
    int totalNumberOfEnemiesSpawned{};

    // Functions
    Vector2f getMoveTarget() const;    // Update the point towards which all enemies move at intervals
    Vector2f randomSpawnPoint() const; // Decide where the enemy should be spawned at.
    void swapVector(vector<Enemy*>& from, vector<Enemy*>& to, Enemy* enemy);
    void spawnEnemy();             // Retrieve enemy from allBenchedEnemies
    void benchEnemy(Enemy* enemy); // Put an enemy back in the inactive stack
};
