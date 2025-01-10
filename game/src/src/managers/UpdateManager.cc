#include "managers/UpdateManager.h"
#include "enemy/Enemy.h"
#include "entities/Collider.h"
#include <SFML/Graphics/RenderWindow.hpp>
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

void UpdateManager::draw(RenderWindow* renderWindow)
{
    for (Entity* drawable : updateable)
    {
        renderWindow->draw(*drawable);
    }
}

void UpdateManager::update(float delta)
{
    CollisionManager::getInstance().update();

    for (Collider* collider : updateable)
    {
        if (dynamic_cast<Player*>(collider))
        {
        }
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
