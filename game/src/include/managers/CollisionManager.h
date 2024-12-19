#pragma once

#include "Common.h"
#include "entities/Collider.h"
#include "entities/Entity.h"
#include "weapons/Attack.h"

class Attack;

class CollisionManager
{
public:
    static CollisionManager& getInstance();
    void update(float delta);
    void addMovableCollider(Collider*);
    void addStationaryCollider(Collider*);
    void removeCollider(Collider*);
    vector<Attack*> getAttacks();
    void emptyColliders();

    /* @brief Used by GameState to get all colliders within view during DEBUG
     */
    vector<Collider*> getCollidersDebugRect(FloatRect const&);

private:
    CollisionManager() = default;

    static CollisionManager* instance;

    void updateLogic(float delta);
    void cleanColliders();
    void checkCollisions(vector<Collider*>& first, vector<Collider*>& second);

    vector<Collider*> movableColliders{};
    vector<Collider*> stationaryColliders{};
    vector<Collider*> graveyard{};
};
