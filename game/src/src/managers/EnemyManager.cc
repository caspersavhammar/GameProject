#include "../include/managers/EnemyManager.h"
#include <cstdlib>
#include <ctime>

EnemyManager::EnemyManager(const Player* _player) : player(_player), countDown{2}, numberOfEnemiesToSpawn{1}
{
    // Populate benchedEnemies with 25 new MeleeEnemy instances
    for (int i = 0; i < 50; ++i)
    {
        benchedEnemies.push_back(new MeleeEnemy());
    }

    // cout << "populated benchedEnemies with:" << benchedEnemies.size() << endl;
}

EnemyManager::~EnemyManager()
{
    // Clean up benchedEnemies
    for (Enemy* enemy : benchedEnemies)
    {
        delete enemy;
    }
}

void EnemyManager::SpawnNewEnemy()
{
    // TODO: Currently only creates one enemy.
    for (Enemy* i : benchedEnemies)
    {
        if ((i->activeInTheField) == false)
        {
            i->activeInTheField = true;
            i->setPosition(RandomSpawnPoint());
            return;
        }
    }
}

void EnemyManager::BenchEnemy(Enemy* deadEnemy)
{
    deadEnemy->activeInTheField = false;
}

Vector2f EnemyManager::RandomSpawnPoint()
{
    srand(time(0));
    return spawnPositions[rand() % 8];
}

void EnemyManager::tick(float const& delta)
{
    // When countdown reaches zero
    if (countDown <= 0)
    {
        countDown = timeBetweenSpawn;

        if (timeBetweenSpawn > 0.1f)
        {
            // If timeBetweenSpawns is still fairly long, just make the wait-time between each spawn slightly shorter.
            timeBetweenSpawn -= delta;
        }
        else
        {
            // If timeBetweenSpawns is too short, increase the wait-time and increase the number of enemies that are
            // spawned every time.
            ++numberOfEnemiesToSpawn;
            timeBetweenSpawn = numberOfEnemiesToSpawn + 2;
        }

        // Spawn new enemy
        for (int i{}; i < numberOfEnemiesToSpawn; ++i)
        {
            SpawnNewEnemy();
            ++activeEnemies;
        }
    }

    countDown -= delta;

    for (Enemy* enemy : benchedEnemies)
    {
        if (enemy->activeInTheField)
        {
            enemy->tick(delta, player->getPosition());
        }
    }
}