#pragma once

#include "entities/Collider.h"

class UpdateManager
{
public:
    static UpdateManager& getInstance();

    // TODO: rename
    void addToUpdateVector(Collider*);
    void update(float delta);

private:
    UpdateManager() = default;
    static UpdateManager* instance;

    vector<Collider*> updateable{};
    vector<Collider*> graveyard{};
};
