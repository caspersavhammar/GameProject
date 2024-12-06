#include "managers/CollisionManager.h"

void CollisionManager::update()
{
    vector<Entity*> tmp{colliders};

    for (Entity* collider : colliders)
    {
        tmp.erase(tmp.begin());

        for (Entity* collidas : tmp)
        {
            cout << collidas->getHP() << endl;

            if (collider->getGlobalBounds().intersects(collidas->getGlobalBounds()))
            {
                collider->on_collision(*collidas);
                collidas->on_collision(*collider);
            };
        }
        cout << endl;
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
