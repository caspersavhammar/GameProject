#include "managers/EnemyManager.h"

EnemyManager::EnemyManager(Player* player, const View* gameView) :
    player{player}, gameView{gameView}, wave{1}, enemiesToSpawn{2}, spawnInterval{8.f}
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

    maximumNumberOfAllowedEnemies = cachedEnemies.size();
}

EnemyManager::~EnemyManager()
{
    for (Enemy* enemy : cachedEnemies)
    {
        delete enemy;
    }
}

Vector2f EnemyManager::calculatePlayerPos() const
{
    Vector2f pos{player->getPosition()};
    Vector2f dir{player->getDirection()};

    // Get position slightly ahead of player
    return {pos.x + (dir.x * 10), pos.y + (dir.y * 10)};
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
    ++currentNumberOfActiveEnemies;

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
    --currentNumberOfActiveEnemies;
}

void EnemyManager::tick(float delta)
{
    // Debug
    if (NO_ENEMIES)
    {
        return;
    }

    Vector2f playerCurrentPos{calculatePlayerPos()};

    for (Enemy* enemy : activeEnemies)
    {
        if (enemy->activeInTheField)
            enemy->tick(delta, playerCurrentPos);
        else
            benchEnemy(enemy);
    }

    countDown -= delta;

    if (countDown <= 0)
    {
        countDown = spawnInterval / enemiesToSpawn;
        spawnEnemy();

        enemiesSpawnedInThisWave++;

        // Kolla om alla fiender i vågen har spawnats
        if (enemiesSpawnedInThisWave >= enemiesToSpawn)
        {
            advanceToNextWave();
        }
    }
}

void EnemyManager::advanceToNextWave()
{
    ++wave;
    enemiesToSpawn = 1 + wave;
    enemiesSpawnedInThisWave = 0;
    ++spawnInterval;
}