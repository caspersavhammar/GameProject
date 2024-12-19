#pragma once

#include "Functions.h"
#include "entities/Animation.h"
#include "entities/Collider.h"
#include "player/Player.h"
#include "weapons/Attack.h"

/** @file Enemy.h
 *  @brief Base class for all Enemies.
 */

class Player;

/** @brief Enemy class. */
class Enemy : public Collider
{
public:
    /** @brief Constructor. */
    Enemy(const Player* player);

    /** @brief Destructor. */
    virtual ~Enemy() = default;

    /** @brief tick() inherited from Collider. CURRENTLY NOT IN USE, as Enemy requires a reference to the player.
     *  @param delta Time since last update in seconds.
     */
    void tick(float delta) override { (void)delta; };

    /** @brief A custom tick that includes a reference to the player
     *  @param delta Time since last update in seconds.
     *  @param playerPos Vector2f player position.
     */
    void tick(float const delta, Vector2f const& playerPos);

    /** @brief Draw the enemy + enemy damage numbers.
     *  @param window The window to draw the enemy on.
     */
    void draw(RenderWindow* window) const;

    /** @brief Handle collision with other entities.
     *  @param other Entity collided with.
     */
    virtual void onCollision(Collider const& other) override;

    /** @brief Is the ennemy currently in play or on the "bench". Used by EnemyManager.
     */
    bool activeInTheField{};

    int xpDrop{10};

protected:
    /** @brief Check whether the enemy can move to the intended destination
     *  @param dest Vector2f destination from player.
     *  @returns True is enemy can move.
     */
    bool canMove(Vector2f const dest);

    /** @brief Custom move function, moving towards the player's location.
     *  @param delta Time since last update in seconds.
     *  @param playerPos Vector2f player position.
     */
    void move(float const delta, Vector2f const& playerPos);

    /* @brief Update destination (the player's position) at intervals
     *  @param newPos Vector2f desired position to move to.
     */
    void updateDestination(Vector2f const newPos);

    /** @brief Triggered when the enemy collides with an Attack
     * @param damage int damage to take from Attack
     */
    void onAttacked(int const damage);

    /** @brief Triggered by tick when the enemy is immortal
     * @brief Add a "floating" number above the enemy representing damage.
     *  @param damage The damage to show.
     */
    void addDamageNumber(int const damage);

    /** @brief Triggered by tick when the enemy has taken damage
     *  @param delta Time since last update in seconds.
     */
    void bounceBackTick(float const delta);

    /** @brief What should the enemy do when player is within reach?
     *  @param playerPos Vector2f player position.
     */
    virtual void playerWithinReach(Vector2f const& playerPos, float const delta) = 0;

    /* How fast should the enemy be.
     */
    float speed;

    /* @brief How far is the enemy currently standing form the player
     */
    float distanceFromPlayer;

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

    /** @brief A countdown so that the enemy is only hurt once by every attack. */
    float immortalTime{};

    /** @brief Struct representing floating damage. Damage message above enemy. */
    struct DamageNumber
    {
        Text text;
        float lifetime;
        Vector2f offset;
    };

    /** @brief List of DamageNumbers. History of taken damage. */
    vector<DamageNumber> damageNumbers;

    Animation animation;
};
