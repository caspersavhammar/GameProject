#pragma once

class Player;
#include "managers/CollisionManager.h"
#include <chrono>

class Weapon
{
public:
    Weapon(CollisionManager& cm, Player* player, float cooldown);
    // virtual void attack(Vector2f targetPos) = 0;
    virtual void attack(Vector2f const targetPos, Vector2f const rotation) = 0;

protected:
    virtual void setup() {};
    bool onCooldown();
    CollisionManager cm;
    Player* player{nullptr};

    std::chrono::milliseconds lastActivation{};
    float cooldown{};
    float countdown{};
};
