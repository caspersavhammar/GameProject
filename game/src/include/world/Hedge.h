#pragma once

#include "Common.h"
#include "managers/TextureManager.h"

class Hedge : public Sprite
{
public:
    /** @brief Constructor.
     *  @param x X-coordinate for hedge tile position.
     *  @param y Y-coordinate for hedge tile position.
     */
    Hedge(float const x, float const y, int const part);
};
