#pragma once
class weapon;
#include "Common.h"
#include "entities/Entity.h"
#include "managers/TextureManager.h"
#include "weapons/Weapon.h"

class Player : public Entity
{
public:
    Player();
    ~Player();

    void tick(float delta);
    void on_collision(Entity& other) override;
    void setDirection(Vector2f const& direction);
    void attack(bool rightHand, Vector2f targetPos);

    void upgradeSpeed();
    void upgradeMaxHP();

    Vector2f getDirection() const { return direction; };

private:
    bool canMove(Vector2f newPos);
    void move(float delta);

    Vector2f direction{0.0f, 0.0f};
    float speed{500.0f};
    float maxSpeed{800.0f};

    Weapon* currentLeftHandWeapon;
    Weapon* currentRightHandWeapon;
};
