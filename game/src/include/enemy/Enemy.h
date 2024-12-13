#pragma once
#include "entities/Collider.h"
#include "managers/TextureManager.h"
#include "player/Player.h"
#include "weapons/Attack.h"

class Enemy : public Collider
{
public:
    // Constructor
    Enemy() :
        speed{300.f}, updateFrequency{0.5f}, countDown{updateFrequency}, immortalDuration{0.2f},
        immortalTime{immortalDuration}
    {
    }
    virtual ~Enemy() = default;

    virtual void tick(float delta) override {};

    // Functions
    virtual void tick(float delta, Vector2f const& playerPos) = 0;
    virtual void move(float delta, Vector2f const& playerPos) = 0;
    virtual void on_collision(Collider const& other) = 0;
    virtual void onAttacked(int const damage) = 0;

    // Variables
    bool activeInTheField;

protected:
    virtual void bounceBack(float delta) = 0;

    float speed;
    float distance;
    Vector2f destination;
    Vector2f direction;
    float updateFrequency;
    float countDown;

    // Variables used for taking damage:
    bool immortal; // After taking damage, the enemy is immortal for a short while.
    float immortalDuration;
    Vector2f bounceStart;
    float immortalTime; // A countdown so that the enemy is only hurt once by every attack.
};
