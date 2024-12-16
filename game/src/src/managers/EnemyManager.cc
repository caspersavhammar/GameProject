#include "managers/EnemyManager.h"

EnemyManager::EnemyManager(const Player* player, const View* gameView) : player{player}, gameView{gameView}
{
    // Pre-allocate for 100 enemies.
    for (int i = 0; i < 100; ++i)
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

void EnemyManager::spawnEnemy()
{
    CollisionManager cm{CollisionManager::getInstance()};
    // TODO: Currently only creates one type of enemy.
    for (Enemy* i : cachedEnemies)
    {
        if ((i->activeInTheField) == false)
        {
            cm.addCollider(i);
            i->activeInTheField = true;
            i->setPosition(randomSpawnPoint());
            return;
        }
    }
}

Vector2f EnemyManager::randomSpawnPoint()
{
    Vector2f spawnPoint{gameView->getCenter()};
    spawnPoint.x -= static_cast<float>(WIDTH / 2);
    spawnPoint.y -= static_cast<float>(HEIGHT / 2);

    int side{rand() % 4};
    int w{rand() % WIDTH};
    int h{rand() % HEIGHT};

    switch (side)
    {
    case 0:
        spawnPoint.x += w;
        break;
    case 1:
        spawnPoint.x += w;
        spawnPoint.y += HEIGHT;
        break;
    case 2:
        spawnPoint.y += h;
        break;
    case 3:
        spawnPoint.x += WIDTH;
        spawnPoint.y += h;
        break;
    }

    return spawnPoint;
}

void EnemyManager::benchEnemy(Enemy* deadEnemy)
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
            spawnEnemy();
        }

        for (Enemy* i : activeEnemies)
        {
            if (i->activeInTheField)
            {
                benchEnemy(i);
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
