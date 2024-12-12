#pragma once
#include "Collider.h"
#include "Common.h"
#include "weapons/Weapon.h"

class Player : public Collider
{
public:
    Player();
    ~Player();

    void tick(float delta);

    /** @brief Handle collision with other entities.
     *  @param other Entity the player collided with.
     */
    void on_collision(Collider const& other);

    /** @brief Set player movement direction.
     *  @param direction New movement direction vector.
     */
    void setDirection(Vector2f const& direction);
    void attack(bool rightHand, Vector2f targetPos);

    /** @brief Increase player movement speed. */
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
