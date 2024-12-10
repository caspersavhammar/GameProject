#pragma once
class Player;
#include "managers/CollisionManager.h"

class Weapon
{
public:
    Weapon(CollisionManager& cm, Player* player);
    virtual void attack(Vector2i targetPos) = 0;

protected:
    virtual void setup() {};
    CollisionManager cm;
    Player* player;
};
