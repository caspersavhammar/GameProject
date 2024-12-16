#pragma once

#include "Common.h"
#include "entities/Collider.h"
#include "entities/Entity.h"
#include <algorithm>
// #include <ostream>

class CollisionManager
{
public:
    static CollisionManager& getInstance();
    void update(float delta);
    void addCollider(Collider*);
    void removeCollider(Collider*);
    vector<Collider*>& getEntities();

private:
    CollisionManager() = default;

    static CollisionManager* instance;

    void updateLogic(float delta);
    void cleanColliders();
    void checkCollisions();

    vector<Collider*> colliders;
    vector<Collider*> graveyard;
};
