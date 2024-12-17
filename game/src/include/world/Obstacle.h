#pragma once
#include "entities/Collider.h"

class Obstacle : public Collider
{
public:
    using Collider::Collider;
    void onCollision(const Collider& other) override { (void)other; };
    void tick(float delta) override { (void)delta; };
};
