#pragma once

#include "Collider.h"
#include <vector>

class CollisionManager
{
public:
    void update();
    void addEntity(Collider*);

private:
    std::vector<Collider*> entities;
};
