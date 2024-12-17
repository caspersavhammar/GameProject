#pragma once
#include "entities/Collider.h"

class Obstacle : public Collider
{
public:
    using Collider::Collider;
    void on_collision(const Collider& other) override {};
    void tick(float delta) override {};
};
