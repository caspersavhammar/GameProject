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

    for (Collider* collider : colliders)
    {
        if (Attack * attack{dynamic_cast<Attack*>(collider)})
            attacks.push_back(attack);
    }

    return attacks;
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
        };
    };

    cleanColliders();
}

void CollisionManager::cleanColliders()
{
    for (Collider* e : graveyard)
    {
        instance->colliders.erase(std::remove(instance->colliders.begin(), instance->colliders.end(), e));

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
    for (Collider* e : colliders)
        removeCollider(e);
    cleanColliders();
}

void CollisionManager::addCollider(Collider* collider)
{
    instance->colliders.push_back(collider);
}
