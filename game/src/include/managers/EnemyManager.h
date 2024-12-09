#pragma once
#include "../enemy/Enemy.h"
#include "../enemy/MeleeEnemy.h"
#include "../player/Player.h"
#include "Common.h"

class EnemyManager
{
public:
    // Constructor
    EnemyManager(Player const& player);

private:
    // Variables
    Player const& player; // Reference to the player from which we can the player's position
    int activeEnemies{};
    int maximumAllowedEnemies{};
    float countDown{};
    int numberOfEnemiesToSpawn{};
    float timeBetweenSpawn{};

    vector<Vector2i> const spawnPositions{{0, HEIGHT / 2}, {WIDTH, HEIGHT / 2}, {WIDTH / 2, 0}, {WIDTH / 2, HEIGHT}};

    // Functions:
    Vector2f UpdatePlayerPos(); // Update the point towards which all enemies move at intervals
    void SpawnNewEnemy();       // Retrieve enemy from allBenchedEnemies
    void BenchEnemy(Enemy& deadEnemy);
    Vector2i RandomSpawnPoint();
    void tick(float delta);
};