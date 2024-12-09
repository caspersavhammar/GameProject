#pragma once

#include "Common.h"
#include "entities/Entity.h"

class CollisionManager
{
public:
    void update();
    void addCollider(Entity*);
    void removeEntity(Entity*);
    void printColliders();

private:
    bool checkCollision(Entity* first, Entity* second);
    vector<Entity*> colliders;
};
