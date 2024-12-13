#pragma once

#include "entities/Collider.h"

class Attack : public Collider
{
public:
    // Constructors
    virtual ~Attack();
    Attack(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner);

    virtual void tick(float delta) override = 0;
    virtual void on_collision(Collider const& other) = 0;

    int damage{};

protected:
    void destroy();

    float ttl{};
    float speed{};

    Vector2f targetPos{};
    Vector2f direction{};
    Entity* owner;
};
