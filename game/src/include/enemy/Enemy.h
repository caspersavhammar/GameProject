#pragma once
#include "entities/Collider.h"
// class Player;
#include "Functions.h"
#include "player/Player.h"
#include "weapons/Attack.h"

class Enemy : public Collider
{
public:
    // Constructor
    // Enemy();
    Enemy(const Player* player);
    virtual ~Enemy() = default;

    /** @brief tick() inherited from Collider. CURRENTLY NOT IN USE, as Enemy requires a reference to the player.
     ** @param delta
     */
    // Not used right now
    virtual void tick(float delta) override { (void)delta; };

    // Functions
    virtual void on_collision(Collider const& other) override;

    /** @brief a custom tick that includes a reference to the player */
    void tick(float const delta, Vector2f const& playerPos);

    // Variables
    /** @brief Is the enemy active in the field, or just allocated memory ready to be used? Used by EnemyManager
     */
    bool activeInTheField{};

protected:
    /** @brief Check whether the enemy can move to the intended destination
     */
    bool canMove(Vector2f dest);

    virtual void move(float delta);

    /* @brief Update destination (the player's position) at intervals
     */
    void updateDestination(Vector2f newPos);

    /** @brief Triggered when the enemy collides with an Attack
     */
    void onAttacked(int const damage);

    /** @brief Triggered by tick when the enemy is immortal
     */
    void bounceBackTick(float delta);

    /** @brief What should the enemy do when player is within reach?
     */
    virtual void playerWithinReach(Vector2f const& playerPos) = 0;

    /* How fast should the enemy be.
     */
    float speed;

    /* @brief How far is the enemy currently standing form the player
     */
    float distanceFromPlayer{};

    /* @brief What distance should the enemy stop at
     */
    float distanceFromPlayerToAct;

    /* @brief Where is the enemy currently moving towards
     */
    Vector2f destination;

    /* @Where is the enemy facing (always towards destination)
     */
    Vector2f direction;

    /* @brief How often should the enemy check where player's location
     */
    float updateFrequency;

    /* @brief A timer used by updateFrequency
     */
    float countDown;

    // Variables used for taking damage:
    /* @brief After taking damage, the enemy is immortal for a short while.
     */
    bool immortal;

    /* @brief How long should the enemy be immortal after taking damage
     */
    float immortalDuration;

    /* @brief Where is the enemy standing when taking damage
     */
    Vector2f bounceStart;

    /* @brief A countdown so that the enemy is only hurt once by every attack.
     */
    float immortalTime;
};
