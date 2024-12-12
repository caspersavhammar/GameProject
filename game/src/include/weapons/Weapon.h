#pragma once
class Player;
#include "managers/CollisionManager.h"

class Weapon
{
public:
    Weapon(CollisionManager& cm, Player* player, float cooldown);
    virtual void attack(Vector2f targetPos) = 0;

protected:
    virtual void setup() {};
    CollisionManager cm;
    Player* player;
    float cooldown;
    float reload;
};
