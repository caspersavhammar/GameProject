#pragma once
#include "entities/Entity.h"
#include "managers/TextureManager.h"

class Collider : public Entity
{
public:
    using Entity::Entity;

    virtual void on_collision(Collider const& other) = 0;

    // Hack to update entities in collission manager,
    // maybe we should make an update singleton or
    // pass an update vector all the way?
    virtual void tick(float delta) = 0;
};
