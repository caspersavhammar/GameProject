#include "managers/EnemyManager.h"

EnemyManager::EnemyManager(const Player* _player) :
    player(_player),          // player-referenser
    countDown{2},             // How long between every enemy spawn
    numberOfEnemiesToSpawn{1} // How many enemies do we spawn at the same time?
{
    // Pre-allocate for 10 enemies.
    for (int i = 0; i < 10; ++i)
    {
        cachedEnemies.push_back(new MeleeEnemy());
    }

    // Seed the random generator
    srand(time(NULL));

    maximumAllowedEnemies = cachedEnemies.size();
}

EnemyManager::~EnemyManager()
{
    for (Enemy* enemy : cachedEnemies)
    {
        delete enemy;
    }
}

void EnemyManager::SpawnNewEnemy()
{
    CollisionManager cm{CollisionManager::getInstance()};
    // TODO: Currently only creates one type of enemy.
    for (Enemy* i : cachedEnemies)
    {
        if ((i->activeInTheField) == false)
        {
            cm.addCollider(i);
            i->activeInTheField = true;
            i->setPosition(RandomSpawnPoint());
            return;
        }
    }
}

Vector2f EnemyManager::RandomSpawnPoint()
{
    return spawnPositions[rand() % spawnPositions.size()];
}

void EnemyManager::BenchEnemy(Enemy* deadEnemy)
{
    // deadEnemy->activeInTheField = false;
    cout << "Enemy Died, removing from the field" << endl;
}

void EnemyManager::tick(float delta)
{
    // When countdown reaches zero and there are still enemies to spawn
    if (countDown <= 0 && activeEnemies.size() <= maximumAllowedEnemies)
    {
        countDown = timeBetweenSpawn;

        if (timeBetweenSpawn > 0.2f)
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
        }

        for (Enemy* i : activeEnemies)
        {
            if (i->activeInTheField)
            {
                BenchEnemy(i);
            }
        }
    }

    countDown -= delta;

    Vector2f playerPosAndDir(player->getPosition().x + (player->getDirection().x * 10),
        player->getPosition().y + player->getDirection().y * 10);

    for (Enemy* enemy : cachedEnemies)
    {
        if (enemy->activeInTheField)
        {
            enemy->tick(delta, playerPosAndDir);
        }
    }
}
