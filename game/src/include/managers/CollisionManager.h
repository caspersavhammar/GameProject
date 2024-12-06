#pragma once

#include "Entity.h"
#include <vector>

class CollisionManager
{
public:
    void update();
    void addCollider(Entity*);
    void removeEntity(Entity*);
    void printColliders();

private:
    bool checkCollision(Entity* first, Entity* second);
    std::vector<Entity*> colliders;
};
