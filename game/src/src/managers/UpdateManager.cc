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

void UpdateManager::addToUpdateVector(Collider* collider)
{
    updateable.push_back(collider);
}

void UpdateManager::update(float delta)
{
    for (Collider* collider : updateable)
    {
        if (!collider->tick(delta))
            graveyard.push_back(collider);
    }

    for (Collider* collider : graveyard)
    {
        updateable.erase(std::remove(updateable.begin(), updateable.end(), collider));
        delete collider;
    }
    graveyard.clear();
}
