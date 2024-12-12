#pragma once

#include "entities/Collider.h"

class Attack : public Collider
{
public:
    ~Attack();
    Attack(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner);
    virtual void tick(float delta) override;

    void on_collision(Collider const& other) override;

protected:
    void destroy();

    Vector2f direction{};
    float speed{};
    float ttl{};
    Vector2f targetPos{};
    int damage{};
    Entity* owner;
};
