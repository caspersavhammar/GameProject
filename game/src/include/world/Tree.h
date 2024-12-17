#pragma once

#include "Common.h"
#include "managers/TextureManager.h"
#include "world/Obstacle.h"

class Tree : public Obstacle
{
public:
    /** @brief Constructor.
     *  @param x X-coordinate for tree tile position.
     *  @param y Y-coordinate for tree tile position.
     */
    Tree(float const x, float const y, int const part);
};

class Oak : public Tree
{
public:
    Oak(float const x, float const y, int const part);
};

class Spruce : public Tree
{
public:
    Spruce(float const x, float const y, int const part);
};
