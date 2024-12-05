#pragma once

#include "Sprite.h"

class Collider : public Sprite
{
public:
    Collider() = default;
    virtual ~Collider() = default;
    virtual void on_collision(Collider& other) = 0;

protected:
    Rect<float> collider;
};
