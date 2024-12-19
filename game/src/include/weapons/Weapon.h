#pragma once

#include "managers/CollisionManager.h"

class Player;

class Weapon
{
public:
    Weapon(CollisionManager const& cm, const Entity* owner, float cooldown);
    virtual ~Weapon() = default;
    virtual void attack(Vector2f const& targetPos);                       // Range attacks
    virtual void attack(Vector2f const& targetPos, float const rotation); // Melee-attacks

protected:
    virtual void setup() {};
    bool onCooldown();

    CollisionManager cm;
    const Entity* owner{nullptr};

    Clock cooldownClock{};
    float cooldown{};
    float countdown{};
};
