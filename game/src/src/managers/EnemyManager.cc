#include "managers/EnemyManager.h"
#include "enemy/MeleeEnemy.h"
#include "enemy/ProjectileEnemy.h"
#include "managers/CollisionManager.h"
#include "managers/UpdateManager.h"

EnemyManager::EnemyManager(Player* player, const View* gameView) :
    player{player}, gameView{gameView}, wave{1}, enemiesToSpawn{2}, spawnInterval{4.f}
{
    srand(time(NULL));

    maximumNumberOfAllowedEnemies = cachedEnemies.size();
}

EnemyManager::~EnemyManager() {}

Vector2f EnemyManager::calculatePlayerPos() const
{
    Vector2f pos{player->getPosition()};
    Vector2f dir{player->getDirection()};

    // Get position slightly ahead of player
    return {pos.x + (dir.x * 10), pos.y + (dir.y * 10)};
}

Vector2f EnemyManager::randomSpawnPoint()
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

    Enemy* enemy{};
    if (totalNumberOfEnemiesSpawned % 6 == 0)
    {
        enemy = new ProjectileEnemy(player);
    }
    else
    {
        enemy = new MeleeEnemy(player);
    }

    enemy->activeInTheField = true;
    enemy->setPosition(randomSpawnPoint());

    CollisionManager::getInstance().addMovableCollider(enemy);
    UpdateManager::getInstance().addToUpdateVector(enemy);
}

bool EnemyManager::tick(float delta)
{
    // Debug
    if (NO_ENEMIES)
    {
        return true;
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
    return true;
}

void EnemyManager::advanceToNextWave()
{
    ++wave;
    enemiesToSpawn = 2 * wave;
    enemiesSpawnedInThisWave = 0;
    ++spawnInterval;
}
