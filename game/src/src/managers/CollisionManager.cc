#include "managers/CollisionManager.h"
#include "Common.h"
#include "Entity.h"

void CollisionManager::update()
{
    std::vector<Entity*> tmp{colliders};

    for (Entity* collider : colliders)
    {
        tmp.erase(tmp.begin());

        for (Entity* collidas : tmp)
        {
            cout << collidas->getHP() << std::endl;

            if (collider->getGlobalBounds().intersects(collidas->getGlobalBounds()))
            {
                collider->on_collision(*collidas);
                collidas->on_collision(*collider);
            };
        }
        cout << std::endl;
    };
}

bool CollisionManager::checkCollision(Entity* first, Entity* second)
{
    return true;
}

void CollisionManager::addCollider(Entity* collider)
{
    colliders.push_back(collider);
}
