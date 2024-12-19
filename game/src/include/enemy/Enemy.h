#pragma once

#include "Functions.h"
#include "entities/Collider.h"
#include "player/Player.h"
#include "weapons/Attack.h"

class Player;

class Enemy : public Collider
{
public:
    // Constructor
    Enemy(const Player* player);
    virtual ~Enemy() = default;

    /* @brief tick() inherited from Collider. CURRENTLY NOT IN USE, as Enemy requires a reference to the player.
     */
    void tick(float delta) override { (void)delta; };

    /** @brief a custom tick that includes a reference to the player */
    void tick(float const delta, Vector2f const& playerPos);

    /** @brief Draw the enemy + enemy damage numbers.
     *  @param window The window to draw the enemy on.
     */
    void draw(RenderWindow* window) const;

    // Functions
    virtual void onCollision(Collider const& other) override;

    // Variables
    /** @brief Is the enemy active in the field, or just allocated memory ready to be used? Used by EnemyManager
     */
    bool activeInTheField{};

    int xpDrop{10};

    /** @brief Load a static font for all enemies. */
    static void initFont();

protected:
    /** @brief Check whether the enemy can move to the intended destination
     */
    bool canMove(Vector2f const& dest);

    /* @brief Custom move function, moving towards the player's location.
     */
    void move(float const delta, Vector2f const& playerPos);

    /* @brief Update destination (the player's position) at intervals
     */
    void updateDestination(Vector2f const& newPos);

    /** @brief Triggered when the enemy collides with an Attack
     */
    void onAttacked(int const damage);

    /** @brief Add a "floating" number above the enemy representing damage.
     *  @param damage The damage to show.
     */
    void addDamageNumber(int const damage);

    /** @brief Triggered by tick when the enemy has taken damage
     */
    void dashTick();

    /** @brief What should the enemy do when player is within reach?
     */
    virtual void playerWithinReach(Vector2f const& playerPos) = 0;

    /* How fast should the enemy be.
     */
    float speed{};

    /* @brief How far is the enemy currently standing form the player
     */
    float distanceFromPlayer{};

    /* @brief What distance should the enemy stop at
     */
    float distanceFromPlayerToAct{};

    /* @brief Where is the enemy currently moving towards
     */
    Vector2f destination{};

    /* @Where is the enemy facing (always towards destination)
     */
    Vector2f direction{};

    /* @brief How often should the enemy check where player's location
     */
    const float updateFrequency{};

    /* @brief A timer used by updateFrequency
     */
    float countDown{};

    // Variables used for taking damage:
    /* @brief After taking damage, the enemy is immortal for a short while.
     */
    bool immortal{};

    /* @brief How long should the enemy be immortal after taking damage
     */
    const float immortalDuration{};

    /* @brief A countdown so that the enemy is only hurt once by every attack.
     */
    float immortalTime{};

    /** @brief Struct representing damage. */
    struct DamageNumber
    {
        Text text;
        float lifetime;
        Vector2f offset;
    };

    vector<DamageNumber> damageNumbers;
    static Font damageFont;
};
