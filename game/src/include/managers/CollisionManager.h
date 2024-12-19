#pragma once

#include "Common.h"
#include "entities/Collider.h"
#include "entities/Entity.h"
#include "weapons/Attack.h"

/** @file CollisionManager.h
 *  @brief Singleton manager class for handling collisions between game entities.
 */

class Attack;

/** @brief Singleton manager for collision detection. */
class CollisionManager
{
public:
    /** @brief Get singleton instance of collision manager.
     *  @returns Reference to the singleton instance.
     */
    static CollisionManager& getInstance();

    /** @brief Update collision checks and entity states.
     *  @param delta Time since last update in seconds.
     */
    void update(float delta);

    /** @brief Add a moving entity to collision checking.
     *  @param collider Pointer to movable collider entity.
     */
    void addMovableCollider(Collider*);

    /** @brief Add a static entity to collision checking.
     *  @param collider Pointer to stationary collider entity.
     */
    void addStationaryCollider(Collider*);

    /** @brief Remove an entity from collision checking.
     *  @param collider Pointer to collider to remove.
     */
    void removeCollider(Collider*);

    /** @brief Get all active attacks in the game.
     *  @returns Vector of pointers to Attack objects.
     */
    vector<Attack*> getAttacks();

    /** @brief Clear all colliders from the manager. */
    void emptyColliders();

    /** @brief Get all colliders within a view as rectangles for debugging.
     *  @param rect The view rectangle to check.
     *  @returns Vector of colliders within the rectangle.
     */
    vector<Collider*> getCollidersDebugRect(FloatRect const&);

private:
    /** @brief Private constructor for singleton pattern. */
    CollisionManager() = default;

    /** @brief Update collision logic.
     *  @param delta Time since last update in seconds.
     */
    void updateLogic(float delta);

    /** @brief Remove inactive colliders. */
    void cleanColliders();

    /** @brief Check collisions between two groups of colliders.
     *  @param first First group of colliders.
     *  @param second Second group of colliders.
     */
    void checkCollisions(vector<Collider*>& first, vector<Collider*>& second);

    static CollisionManager* instance;

    vector<Collider*> movableColliders{};
    vector<Collider*> stationaryColliders{};
    vector<Collider*> graveyard{};
};
