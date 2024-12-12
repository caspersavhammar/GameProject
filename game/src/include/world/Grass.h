#pragma once

#include "Common.h"
#include "managers/TextureManager.h"

/** @file Grass.h
 *  @brief Represents grass tile sprites in the game world.
 */

/** @brief Game tile. */
class Grass : public Sprite
{
public:
    /** @brief Constructor.
     *  @param x X-coordinate for grass tile position.
     *  @param y Y-coordinate for grass tile position.
     */
    Grass(float const x, float const y);

private:
    static Texture texture;
};
