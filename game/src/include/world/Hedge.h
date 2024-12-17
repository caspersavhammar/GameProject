#pragma once

#include "Common.h"
#include "entities/Collider.h"
#include "managers/TextureManager.h"
#include "world/Obstacle.h"

class Hedge : public Obstacle
{
public:
    /** @brief Constructor.
     *  @param x X-coordinate for hedge tile position.
     *  @param y Y-coordinate for hedge tile position.
     */
    Hedge(float const x, float const y, int const part);
    void on_collision(const Collider& other) override;
};
