#pragma once

#include "Common.h"
#include "managers/AssetManager.h"
#include "world/Obstacle.h"

/** @file Tree.h
 *  @brief Tree obstacle classes for world decoration and barriers.
 */

/** @brief Base tree obstacle class. */
class Tree : public Obstacle
{
public:
    /** @brief Create new tree tile.
     *  @param x X-coordinate for tree position.
     *  @param y Y-coordinate for tree position.
     *  @param part Which part of the tree to display.
     */
    Tree(float const x, float const y, int const part);
};

/** @brief Oak tree variant. */
class Oak : public Tree
{
public:
    /** @brief Create new oak tree.
     *  @param x X-coordinate for tree position.
     *  @param y Y-coordinate for tree position.
     *  @param part Which part of the tree to display.
     */
    Oak(float const x, float const y, int const part);
};

/** @brief Spruce tree variant. */
class Spruce : public Tree
{
public:
    /** @brief Create new spruce tree.
     *  @param x X-coordinate for tree position.
     *  @param y Y-coordinate for tree position.
     *  @param part Which part of the tree to display.
     */
    Spruce(float const x, float const y, int const part);
};
