#ifndef PLAYER_H
#define PLAYER_H

#include "../entities/Movable.h"
#include "Common.h"

class Player : public Movable
{
public:
    Vector2<float> GetPlayerPos() const;
    Vector2<float> GetPlayerDir() const;

private:
    Vector2<float> playerPos;
    Vector2<float> playerDir;
    void move() override;
    // Weapon currentLeftHandWeapon;
    // Weapon currentRightHandWeapon;
};

#endif