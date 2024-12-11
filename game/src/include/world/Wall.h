#pragma once

#include "Common.h"
#include "managers/TextureManager.h"

/** @file Wall.h
 *  @brief Represents wall tile sprites in the game world.
 */

/** @brief Game tile. */
class Wall : public Sprite
{
public:
    /** @brief Constructor.
     *  @param x X-coordinate for wall tile position.
     *  @param y Y-coordinate for wall tile position.
     */
    Wall(float const x, float const y);

private:
    static Texture texture;
};
