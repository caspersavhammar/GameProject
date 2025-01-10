#pragma once

#include "Common.h"
#include "interfaces/tickable.h"

class UpdateManager
{
public:
    static UpdateManager& getInstance();

    // TODO: rename
    void addToUpdateVector(Tickable*);
    void update(float delta);

private:
    UpdateManager() = default;
    static UpdateManager* instance;

    vector<Tickable*> updateable{};
    vector<Tickable*> graveyard{};
};
