#pragma once

#include "entities/Entity.h"
#include "managers/TextureManager.h"

class Collider : public Entity
{
public:
    using Entity::Entity;

    virtual void onCollision(Collider const& other) = 0;

    virtual void tick(float delta) = 0;
};
