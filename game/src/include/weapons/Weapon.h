#pragma once

class Player;
#include "managers/CollisionManager.h"
#include <chrono>

class Weapon
{
public:
    Weapon(CollisionManager& cm, Player* player, float cooldown);
    virtual void attack(Vector2f const targetPos);                       // Range attacks
    virtual void attack(Vector2f const targetPos, float const rotation); // Melee-attacks

protected:
    virtual void setup() {};
    bool onCooldown();
    CollisionManager cm;
    Player* player{nullptr};

    std::chrono::milliseconds lastActivation{};
    float cooldown{};
    float countdown{};
};
