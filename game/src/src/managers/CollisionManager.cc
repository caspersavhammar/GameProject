#include "managers/CollisionManager.h"
#include "Entity.h"
#include <algorithm>
#include <iterator>
#include <ostream>
#include <pstl/glue_algorithm_defs.h>

CollisionManager* CollisionManager::instance;

CollisionManager& CollisionManager::getInstance()
{
    if (!instance)
    {
        instance = new CollisionManager();
    }

    return *instance;
}

void CollisionManager::update()
{
    vector<Entity*> tmp{instance->colliders};

    for (Entity* collider : instance->colliders)
    {
        tmp.erase(tmp.begin());

        for (Entity* collidas : tmp)
        {
            if (collider->getGlobalBounds().intersects(collidas->getGlobalBounds()))
            {
                // auto it = std::find(instance->colliders.begin(), colliders.end(), collidas);
                // int i = std::distance(instance->colliders.begin(), it);

                // Entity* other{instance->colliders.at(i)};

                collider->on_collision(*collidas);

                collidas->on_collision(*collider);
            };
        }
        cout << endl;
    };

    cout << "graveyard size pre: " << instance->graveyard.size() << "\n";
    cout << "instance->colliders size pre: " << colliders.size() << "\n";
    for (Entity* e : instance->graveyard)
    {
        instance->colliders.erase(std::remove(instance->colliders.begin(), instance->colliders.end(), e));
    }

    instance->graveyard.erase(instance->graveyard.begin(), instance->graveyard.end());
    cout << "instance->colliders size post: " << colliders.size() << "\n";
}

bool CollisionManager::checkCollision(Entity* first, Entity* second)
{
    return true;
}

void CollisionManager::removeEntity(Entity* entity)

{
    instance->graveyard.push_back(entity);
    cout << graveyard.size();
}

void CollisionManager::addCollider(Entity* collider)
{
    instance->colliders.push_back(collider);
}
