#include "../include/managers/EnemyManager.h"
#include <cstdlib>
#include <ctime>

EnemyManager::EnemyManager(Player const& _player) : player(_player), countDown{2} {}

void EnemyManager::SpawnNewEnemy()
{
    MeleeEnemy randEnemy = MeleeEnemy(RandomSpawnPoint());
}

void EnemyManager::BenchEnemy(Enemy& deadEnemy) {}

Vector2f EnemyManager::UpdatePlayerPos()
{
    return player.getPosition();
}

Vector2i EnemyManager::RandomSpawnPoint()
{
    srand(time(0));
    return spawnPositions[rand() % 4];
}

void EnemyManager::tick(float delta)
{
    if (countDown <= 0)
    {
        countDown = timeBetweenSpawn;

        if (timeBetweenSpawn > 0.1f)
        {
            timeBetweenSpawn -= delta;
        }
        else
        {
            ++numberOfEnemiesToSpawn;
            timeBetweenSpawn = numberOfEnemiesToSpawn + 2;
        }

        // Spawn new enemy
        for (int i{}; i < numberOfEnemiesToSpawn; ++i)
        {
            SpawnNewEnemy();
            cout << "Enemy Spawned!" << endl;
        }
    }

    countDown -= delta;
}