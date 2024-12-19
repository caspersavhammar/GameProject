#include "managers/EnemyManager.h"

EnemyManager::EnemyManager(Player* player, const View* gameView) :
    player{player}, gameView{gameView}, numberOfEnemiesToSpawn{2}, maximumAllowedEnemies{6}
{
    Enemy::initFont();

    // Pre-allocate for 100 enemies.
    for (int i{0}; i < 100; ++i)
    {
        cachedEnemies.push_back(new MeleeEnemy(player));
    }

    for (int i{0}; i < 4; ++i)
    {
        cachedEnemies.push_back(new ProjectileEnemy(player));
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

Vector2f EnemyManager::getMoveTarget() const
{
    Vector2f pos{player->getPosition()};
    Vector2f dir{player->getDirection()};

    return {pos.x + dir.x * 10, pos.y + dir.y * 10};
}

Vector2f EnemyManager::randomSpawnPoint() const
{
    Vector2f spawnPoint{gameView->getCenter()};
    spawnPoint.x -= static_cast<float>(WIDTH / 2);
    spawnPoint.y -= static_cast<float>(HEIGHT / 2);

    int side{static_cast<int>(rand() % 4)};
    int w{static_cast<int>(rand() % WIDTH)};
    int h{static_cast<int>(rand() % HEIGHT)};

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

void EnemyManager::swapVector(vector<Enemy*>& from, vector<Enemy*>& to, Enemy* enemy)
{
    to.push_back(enemy);
    from.erase(std::remove(from.begin(), from.end(), enemy), from.end());
}

void EnemyManager::spawnEnemy()
{
    CollisionManager cm{CollisionManager::getInstance()};

    ++totalNumberOfEnemiesSpawned;

    // Every 8th enemy should be a range-enemy
    if (totalNumberOfEnemiesSpawned % 8 == 0)
    {
        for (Enemy* i : cachedEnemies)
        {
            const ProjectileEnemy* rangedenemy{dynamic_cast<const ProjectileEnemy*>(i)};

            if (rangedenemy && !i->activeInTheField)
            {
                swapVector(cachedEnemies, activeEnemies, i);
                cm.addMovableCollider(i);
                i->activeInTheField = true;
                i->setPosition(randomSpawnPoint());
                return;
            }
        }
    }

    for (Enemy* i : cachedEnemies)
    {
        if (!i->activeInTheField)
        {
            swapVector(cachedEnemies, activeEnemies, i);
            cm.addMovableCollider(i);
            i->activeInTheField = true;
            i->setPosition(randomSpawnPoint());
            return;
        }
    }
}

void EnemyManager::benchEnemy(Enemy* enemy)
{
    CollisionManager cm{CollisionManager::getInstance()};
    cm.removeCollider(enemy);
    swapVector(activeEnemies, cachedEnemies, enemy);
    player->addXP(enemy->xpDrop);
}

void EnemyManager::tick(float delta)
{
    if (NO_ENEMIES)
    {
        return;
    }

    for (Enemy* i : activeEnemies)
    {
        if (!i->activeInTheField)
            benchEnemy(i);
    }

    // When countdown reaches zero and there are still enemies to spawn
    if (countDown <= 0 && static_cast<int>(activeEnemies.size()) <= maximumAllowedEnemies)
    {
        countDown = timeBetweenSpawn;

        if (timeBetweenSpawn > 0.2f)
        {
            // If timeBetweenSpawns is still fairly long, just make the wait-time between each spawn slightly shorter.
            timeBetweenSpawn -= delta;
        }
        else
        {
            // If timeBetweenSpawns is shorter than 0.2 sec, reset the wait-time and increase the number of enemies that
            // are spawned every time.
            ++numberOfEnemiesToSpawn;
            timeBetweenSpawn = numberOfEnemiesToSpawn + 2;
        }

        // Spawn new enemy
        for (int i{}; i < numberOfEnemiesToSpawn; ++i)
        {
            spawnEnemy();
        }
    }

    countDown -= delta;

    for (Enemy* enemy : activeEnemies)
    {
        if (enemy->activeInTheField)
        {
            enemy->tick(delta, getMoveTarget());
        }
    }
}
