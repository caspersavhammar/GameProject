#pragma once

#include "Common.h"
#include "Entity.h"

class attack
{
public:
    attack(float ttl, Vector2<int> pos, Vector2<int> targetPos, int damage, Collider* owner, Rect<float> size) :
        ttl{ttl}, targetPos{targetPos}, damage{damage}, owner{owner}, shape{size} {};

private:
    float ttl;
    Vector2<int> targetPos;
    int damage;
    Collider* owner;
    Rect<float> shape;
};
