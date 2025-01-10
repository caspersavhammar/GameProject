#include "managers/UpdateManager.h"
#include "entities/Collider.h"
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
void UpdateManager::cleanup()
{
    for (Collider* collider : updateable)
    {
        delete collider;
        collider = nullptr;
    }
    updateable.clear();
    graveyard.clear();
}

void UpdateManager::addToUpdateVector(Collider* collider)
{
    instance->updateable.push_back(collider);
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
        collider = nullptr;
    }
    graveyard.clear();
}
