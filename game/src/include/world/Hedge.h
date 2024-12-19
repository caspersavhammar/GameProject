#pragma once

#include "entities/Collider.h"
#include "world/Obstacle.h"

/** @file Hedge.h
 *  @brief Obstacle tile representing hedges in the game world.
 */

/** @brief Hedge obstacle class for world boundaries and barriers. */
class Hedge : public Obstacle
{
public:
    /** @brief Create new hedge tile.
     *  @param x X-coordinate for hedge position.
     *  @param y Y-coordinate for hedge position.
     *  @param part Which part of the hedge to display.
     */
    Hedge(float const x, float const y, int const part);
};
