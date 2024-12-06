#pragma once

#include "Common.h"
#include "entities/Entity.h"
#include "managers/TextureManager.h"

class Player : public Entity
{
public:
    Player();
    ~Player();

    void tick(float delta);
    void on_collision(Entity& other) override;
    void setDirection(Vector2f const& direction);

    Vector2f getDirection() const { return direction; };

private:
    bool canMove(Vector2f newPos);
    void move(float delta);

    Vector2f direction{0.0f, 0.0f};
    Vector2f speed{500.0f, 500.0f};

    // Weapon currentLeftHandWeapon;
    // Weapon currentRightHandWeapon;
};
