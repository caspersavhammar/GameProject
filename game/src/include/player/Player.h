#pragma once

#include "Common.h"
#include "entities/Movable.h"

class Player : public Movable
{
public:
    Vector2<float> GetPlayerPos() const;
    Vector2<float> GetPlayerDir() const;

    void receiveInput(Vector2f const& dir = Vector2f(0.f, 0.f), bool const& atkBtnPressed = false,
        bool const& shootBtnPressed = false, bool const& pauseBtnPressed = false);

private:
    bool canMove(Vector2<float> newPos) override;
    void move(Vector2<float> newPos) override;
    // Weapon currentLeftHandWeapon;
    // Weapon currentRightHandWeapon;
};
