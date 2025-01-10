#include "managers/CollisionManager.h"
#include <algorithm>
#include <pthread.h>

CollisionManager* CollisionManager::instance;

CollisionManager& CollisionManager::getInstance()
{
    if (!instance)
    {
        instance = new CollisionManager();
    }

    return *instance;
}

vector<Attack*> CollisionManager::getAttacks()
{
    cleanColliders();
    vector<Attack*> attacks{};

    for (Collider* collider : movableColliders)
    {
        if (Attack * attack{dynamic_cast<Attack*>(collider)})
            attacks.push_back(attack);
    }

    return attacks;
}

void CollisionManager::update()
{
    checkCollisions(movableColliders, movableColliders);
    checkCollisions(movableColliders, stationaryColliders);
}

void CollisionManager::checkCollisions(vector<Collider*>& first, vector<Collider*>& second)
{
    for (Collider* collider : first)
    {
        for (Collider* collidas : second)
        {
            cout << "I am" << endl;
            // Check if any of the objects is in the graveyard in which case it is deleted after every collision.
            if (std::find(graveyard.begin(), graveyard.end(), collidas) != graveyard.end())
                continue;

            if (std::find(graveyard.begin(), graveyard.end(), collider) != graveyard.end())
                break;

            if (collider->getGlobalBounds().intersects(collidas->getGlobalBounds()))
            {
                cout << "BONK!!" << endl;
                collider->onCollision(*collidas);

                if (std::find(graveyard.begin(), graveyard.end(), collidas) != graveyard.end())
                    continue;

                if (std::find(graveyard.begin(), graveyard.end(), collider) != graveyard.end())
                    break;

                collidas->onCollision(*collider);
            }
        }
    }
    cleanColliders();
}

void CollisionManager::cleanColliders()
{
    for (Collider* e : graveyard)
    {
        instance->movableColliders.erase(
            std::remove(instance->movableColliders.begin(), instance->movableColliders.end(), e));
    }

    instance->graveyard.erase(instance->graveyard.begin(), instance->graveyard.end());
}

void CollisionManager::removeCollider(Collider* entity)
{
    instance->graveyard.push_back(entity);
}

void CollisionManager::emptyColliders()
{
    for (Collider* e : movableColliders)
        removeCollider(e);

    stationaryColliders.erase(stationaryColliders.begin(), stationaryColliders.end());

    cleanColliders();
}

vector<Collider*> CollisionManager::getCollidersDebugRect(FloatRect const& viewBounds)
{
    vector<Collider*> colliders;

    // Fetch all colliders within the view
    for (Collider* c : stationaryColliders)
    {
        if (viewBounds.intersects(c->getGlobalBounds()))
        {
            colliders.push_back(c);
        }
    }

    return colliders;
}

void CollisionManager::addMovableCollider(Collider* collider)
{
    cout << "movablecolliders: " << instance->movableColliders.size() << endl;
    instance->movableColliders.push_back(collider);
}

void CollisionManager::addStationaryCollider(Collider* collider)
{
    instance->stationaryColliders.push_back(collider);
}
