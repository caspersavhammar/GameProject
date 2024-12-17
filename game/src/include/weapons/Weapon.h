#pragma once

class Player;
#include "managers/CollisionManager.h"
#include <chrono>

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

    std::chrono::milliseconds lastActivation{};
    float cooldown{};
    float countdown{};
};
