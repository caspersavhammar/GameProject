#pragma once
#include "entities/Collider.h"
#include "managers/TextureManager.h"

class Enemy : public Collider
{
public:
    // Constructor
    Enemy() : speed{300.f}, updateFrequency{0.5f}, countDown{updateFrequency} {}
    virtual ~Enemy() = default;

    void tick(float delta) override {};
    virtual void tick(float delta, Vector2f const& playerPos) = 0;
    virtual void move(float delta, Vector2f const& playerPos) = 0;
    bool activeInTheField;

protected:
    float speed;
    float distance;
    Vector2f destination;
    Vector2f direction;
    float updateFrequency;
    float countDown;
};
