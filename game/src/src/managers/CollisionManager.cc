#include "managers/CollisionManager.h"
#include "enemy/Enemy.h"
#include "entities/Entity.h"
#include "weapons/Attack.h"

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
    vector<Attack*> attacks{};

    for (Collider* collider : movableColliders)
    {
        if (Attack * attack{dynamic_cast<Attack*>(collider)})
            attacks.push_back(attack);
    }

    return attacks;
}

void CollisionManager::updateLogic(float delta)
{
    for (Collider* collider : instance->movableColliders)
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
    vector<Collider*> tmp{instance->movableColliders};

    // check movable against movable

    for (Collider* collider : instance->movableColliders)
    {
        tmp.erase(tmp.begin());

        for (Collider* collidas : tmp)
        {
            if (collider->getHitbox()->getGlobalBounds().intersects(collidas->getHitbox()->getGlobalBounds()))
            {
                collider->onCollision(*collidas);

                collidas->onCollision(*collider);
            }
        }
    }

    for (Collider* collider : movableColliders)
    {
        for (Collider* collidas : stationaryColliders)
        {
            if (collider->getHitbox()->getGlobalBounds().intersects(collidas->getHitbox()->getGlobalBounds()))
            {
                collider->onCollision(*collidas);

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

        // only delete unnamed attacks
        if (dynamic_cast<Attack*>(e) != nullptr)
            delete e;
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
    cleanColliders();
}

vector<Collider*> CollisionManager::getCollidersDebugRect(FloatRect const& viewBounds)
{
    vector<Collider*> colliders;

    // Fetch all colliders within the view
    for (Collider* c : stationaryColliders)
    {
        if (viewBounds.intersects(c->getHitbox()->getGlobalBounds()))
        {
            colliders.push_back(c);
        }
    }

    return colliders;
}

void CollisionManager::addMovableCollider(Collider* collider)
{
    instance->movableColliders.push_back(collider);
}

void CollisionManager::addStationaryCollider(Collider* collider)
{
    instance->stationaryColliders.push_back(collider);
}
