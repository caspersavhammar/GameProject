#pragma once
#include "entities/Entity.h"
#include "managers/TextureManager.h"
#include <SFML/Graphics/Shape.hpp>

class Collider : public Entity
{
public:
    using Entity::Entity;
    ~Collider();

    virtual void onCollision(Collider const& other) = 0;

    // Hack to update entities in collission manager,
    // maybe we should make an update singleton or
    // pass an update vector all the way?
    virtual void tick(float delta) = 0;

    virtual const sf::Shape* getHitbox() const;
    virtual void setHitbox(const sf::Shape*);

private:
    const sf::Shape* hitbox{};
};
