#pragma once

#include "Common.h"
#include "entities/Movable.h"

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
