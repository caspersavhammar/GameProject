#pragma once

#include "Common.h"
#include "Entity.h"

class Player : public Entity
{
public:
    ~Player() = default;
    Vector2f getPlayerPos() const;
    Vector2f getPlayerDir() const;

    void receiveInput(Vector2f const& dir = Vector2f(0.f, 0.f), bool const& atkBtnPressed = false,
        bool const& shootBtnPressed = false, bool const& pauseBtnPressed = false);

    void on_collision(Entity& other) override;

private:
    bool canMove(Vector2f newPos);
    void move(Vector2f newPos, float delta);
    void tick(float delta);
    Vector2f direction;
    Vector2f speed;
    // Weapon currentLeftHandWeapon;
    // Weapon currentRightHandWeapon;
};
