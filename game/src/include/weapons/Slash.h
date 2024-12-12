#pragma once

#include "Attack.h"
#include "Collider.h"

class Slash : public Attack
{
public:
    Slash(Vector2f startPos, Vector2f targetPos, Entity* player);
    void on_collision(Collider& other);
};
