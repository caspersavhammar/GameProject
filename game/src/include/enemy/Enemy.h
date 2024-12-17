#pragma once
#include "entities/Collider.h"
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

    // Not used right now
    void tick(float delta) override {};

    // Functions
    virtual void tick(float delta, Vector2f const& playerPos);
    virtual void move(float delta, Vector2f const& playerPos);
    virtual void on_collision(Collider const& other) override;
    virtual void onAttacked(int const damage);

    // Variables
    bool activeInTheField{};

protected:
    virtual void bounceBack(float delta);

    float speed;
    float distance{};
    Vector2f destination;
    Vector2f direction;
    float updateFrequency;
    float countDown;

    // Variables used for taking damage:
    bool immortal{}; // After taking damage, the enemy is immortal for a short while.
    float immortalDuration;
    Vector2f bounceStart;
    float immortalTime; // A countdown so that the enemy is only hurt once by every attack.
};
