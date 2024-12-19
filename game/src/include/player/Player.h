#pragma once

#include "Common.h"
#include "Functions.h"
#include "enemy/Enemy.h"
#include "entities/Animation.h"
#include "entities/Collider.h"
#include "managers/CollisionManager.h"
#include "weapons/Bow.h"
#include "weapons/Sword.h"
#include "world/Obstacle.h"
#include "world/World.h"

/** @file Player.h
 *  @brief Main player character class.
 */

class Enemy;

class Player : public Collider

/** @brief Main player character class. */
{
public:
    /** @brief Constructor initializing player attributes and sprite.
     *  @param world A World* to be used for border detection.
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

    /** @brief Attack using a weapon and in a direction.
     *  @param rightHand Use rightHand weapon (true) or left (false)?
     *  @param targetPos Which direction should the player attack in?
     */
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
    void dash(int dashLength = 125);

    /** @brief Increase player XP.
     *  @param val Increases by integer val.
     */
    void addXP(int amount);

    /** @brief Get player XP.
     *  @returns XP int.
     */
    static int getXP() { return XP; };

    /** @brief sets player XP to 0.*/
    static void resetXP();

    virtual FloatRect getHitbox() const;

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

    /** @brief Animates player.
     *  @param delta Time since last update in seconds.
     */
    void animate(float delta);

    /** @brief Check if player can move to new position.
     *  @returns True if player can take damage.
     */
    bool canTakeDamage();

    /** @brief lowers current HP by amount.
     *  @param amount (int) of HP to remove.
     */
    void takeDamage(int amount);

    bool isDead{};
    Clock damageClock;

    World* world;

    Animation animation;

    Vector2f direction{0.f, 0.f};
    // Separate vector for getting the most recent movement-drection, as other modules need it.
    Vector2f mostRecentDirection{0.f, 0.f};
    Vector2f preAnimateDirection{};
    // Used to store what directions the player cannot move in when blocked by obstacles
    Vector2f blockedDirection{};

    float speed{300.0f};
    const float maxSpeed{500.0f};

    // Dash
    bool dashing;                   // Is the dash currently used?
    float dashTime;                 // A count-down that's used to progress dash
    const float dashDuration{0.6f}; // How fast before the player is able to move again.
    Vector2f dashStart{};           // The position that dash start from
    Vector2f dashTarget{};          // What destination will the dash move towards to
    float dashCoolDown{};           // A countdown to determine how long before the player should be able to dash again?

    Weapon* currentLeftHandWeapon;
    Weapon* currentRightHandWeapon;

    static int XP;
};
