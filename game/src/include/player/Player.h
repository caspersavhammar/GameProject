#pragma once

#include "Common.h"
#include "entities/Movable.h"

class Player : public Movable
{
public:
    ~Player() = default;
    Vector2f getPlayerPos() const;
    Vector2f getPlayerDir() const;

    void receiveInput(Vector2f const& dir = Vector2f(0.f, 0.f), bool const& atkBtnPressed = false,
        bool const& shootBtnPressed = false, bool const& pauseBtnPressed = false);

    void on_collision(Collider& other) override;

private:
    bool canMove(Vector2f newPos) override;
    void move(Vector2f newPos, float delta) override;
    void tick(float delta) override;
    // Weapon currentLeftHandWeapon;
    // Weapon currentRightHandWeapon;
};
