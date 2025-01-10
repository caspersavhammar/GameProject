#include "managers/UpdateManager.h"
#include <algorithm>

UpdateManager* UpdateManager::instance;

UpdateManager& UpdateManager::getInstance()
{
    if (!instance)
    {
        instance = new UpdateManager();
    }

    return *instance;
}

void UpdateManager::addToUpdateVector(Tickable* collider)
{
    instance->updateable.push_back(collider);
}

void UpdateManager::update(float delta)
{
    for (Tickable* collider : updateable)
    {
        if (!collider->tick(delta))
            graveyard.push_back(collider);
    }

    for (Tickable* collider : graveyard)
    {
        updateable.erase(std::remove(updateable.begin(), updateable.end(), collider));
        delete collider;
    }
    graveyard.clear();
}
