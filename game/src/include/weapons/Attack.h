#pragma once

#include "entities/Collider.h"
#include "managers/CollisionManager.h"

class Attack : public Collider
{
public:
    // Constructors
    virtual ~Attack() = default;
    Attack(Vector2f const& startPos, Vector2f const& targetPos, float const ttl, float const speed, int const damage,
        const Entity* owner);

<<<<<<< HEAD
    virtual void tick(float delta) override;
=======
    virtual void tick(float const delta) override;
    virtual void on_collision(Collider const& other) = 0;
>>>>>>> feature-enemy

    int damage{};
    const Entity* owner;

protected:
    void destroy();

    float ttl{};
    float speed{};

    Vector2f targetPos{};
    Vector2f direction{};
};
