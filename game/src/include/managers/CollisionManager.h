#pragma once

#include "Common.h"
#include "entities/Entity.h"

class CollisionManager
{
public:
    static CollisionManager& getInstance();
    void update();
    void addCollider(Entity*);
    void removeEntity(Entity*);
    vector<Entity*>& getEntities();

private:
    CollisionManager() = default;

    static CollisionManager* instance;

    bool checkCollision(Entity* first, Entity* second);
    vector<Entity*> colliders;
    vector<Entity*> graveyard;
};
