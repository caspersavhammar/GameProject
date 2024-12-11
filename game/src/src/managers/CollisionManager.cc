#include "managers/CollisionManager.h"
#include "entities/Entity.h"
#include <algorithm>
#include <ostream>

CollisionManager* CollisionManager::instance;

CollisionManager& CollisionManager::getInstance()
{
    if (!instance)
    {
        instance = new CollisionManager();
    }

    return *instance;
}

vector<Collider*>& CollisionManager::getEntities()
{
    return colliders;
}

void CollisionManager::updateLogic(float delta)
{
    for (Collider* collider : instance->colliders)
    {
        collider->tick(delta);
    }
}

void CollisionManager::update(float delta)
{
    updateLogic(delta);
    checkCollisions();
}

void CollisionManager::checkCollisions()
{
    vector<Collider*> tmp{instance->colliders};

    for (Collider* collider : instance->colliders)
    {
        tmp.erase(tmp.begin());

        for (Collider* collidas : tmp)
        {
            if (collider->getGlobalBounds().intersects(collidas->getGlobalBounds()))
            {
                collider->on_collision(*collidas);

                collidas->on_collision(*collider);
            };
        }
    };

    cleanColliders();
}

void CollisionManager::cleanColliders()
{
    for (Collider* e : graveyard)
    {
        instance->colliders.erase(std::remove(instance->colliders.begin(), instance->colliders.end(), e));
        delete e;
    }

    instance->graveyard.erase(instance->graveyard.begin(), instance->graveyard.end());
}

void CollisionManager::removeCollider(Collider* entity)
{
    {
        instance->graveyard.push_back(entity);
        cout << graveyard.size();
    }
}
void CollisionManager::addCollider(Collider* collider)
{
    instance->colliders.push_back(collider);
}
