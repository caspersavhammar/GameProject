#pragma once
#include "Common.h"

#include "Functions.h"
#include "entities/Animation.h"
#include "entities/Collider.h"
#include "managers/CollisionManager.h"
#include "weapons/Bow.h"
#include "weapons/Sword.h"
#include "world/World.h"

class Player : public Collider
/** @file Player.h
 *  @brief Main player character class.
 */

/** @brief Main player character class. */
{
public:
    /** @brief Constructor initializing player attributes and sprite.
     * @param world A World* to be used for border detection.
     */
    Player(World* world);

    /** @brief Destructor. */
    ~Player();

    /** @brief Switches to gameOverState. */
    void die();

    /** @brief Get if player is dead.
     *  @returns isDead bool.
     */
    bool getIsDead() const { return isDead; };

    /** @brief Update player state.
     *  @param delta Time since last update in seconds.
     */
    void tick(float delta);

    /** @brief Handle collision with other entities.
     *  @param other Entity the player collided with.
     */
    void onCollision(Collider const& other);

    /** @brief Set player movement direction.
     *  @param direction New movement direction vector.
     */
    void setDirection(Vector2f const& direction);
    void attack(bool rightHand, Vector2f targetPos);

    /** @brief Increase player movement speed. */
    void upgradeSpeed();

    /** @brief Increase player maximum health. */
    void upgradeMaxHP();

    /** @brief Increase player current health.
     *  @param val Increases by integer val.
     */
    void upgradeHP(int const val);

    /** @brief Get current movement direction.
     *  @returns Current direction vector.
     */
    Vector2f getDirection() const { return mostRecentDirection; };

    /** @brief Dashes the player a short distance forward, requires that the player is moving
     */
    void dash();

    int getHP() const { return currentHP; };
    int getMaxHP() const { return maxHP; };

    void addXP(int amount);
    static int getXP() { return XP; };
    static void resetXP();

private:
    /** @brief Check if player can move to new position.
     *  @param newPos Position to check.
     *  @returns True if movement is valid.
     */
    bool canMove(Vector2f newPos);

    /** @brief Move player based on current direction.
     *  @param delta Time since last update in seconds.
     */
    void move(float delta);

    /** @brief Animates player. */
    void animate(float delta);

    bool canTakeDamage();
    void takeDamage(int amount);
    bool isDead{};
    Clock damageClock;

    World* world;

    Animation animation;

    Vector2f direction{0.f, 0.f};           // direction is set to 0.f 0.f att the end of every frame.
    Vector2f mostRecentDirection{0.f, 0.f}; // Separate Vector2f for getting the most recent movement-drection, because
    Vector2i blockedDirection{};            // Used to store what directions the player cannot move in.

    float speed{300.0f};
    float maxSpeed{500.0f};

    // Dash
    bool dashing{};
    float dashTime{};
    float dashDuration{0.6f};
    Vector2f dashStart;
    Vector2f dashTarget;

    Weapon* currentLeftHandWeapon;
    Weapon* currentRightHandWeapon;

    static int XP;
};
