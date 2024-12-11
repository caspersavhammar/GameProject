#pragma once

#include "Common.h"

/** @file World.h
 *  @brief Manages the game world's tile-based structure and layout.
 */

/** @brief World class representing all game tiles. */
class World
{
public:
    /** @brief Default constructor. */
    World() = default;

    /** @brief Constructor with world dimensions and tiles.
     *  @param height Height of world in tiles.
     *  @param width Width of world in tiles.
     *  @param tiles Vector of tile positions and sprites.
     */
    World(int const height, int const width, vector<pair<Vector2i, Sprite>>& tiles);

    /** @brief Get all world tiles.
     *  @returns Vector of tile positions and sprites.
     */
    vector<pair<Vector2i, Sprite>> getWorld() const;

    /** @brief Get world height.
     *  @returns Height in tiles.
     */
    int getHeight();

    /** @brief Get world width.
     *  @returns Width in tiles.
     */
    int getWidth();

    /** @brief Get the world size as a Vector2f.
     *  @returns The size as a float vector with width and height.
     */
    Vector2f getWorldSize();

private:
    int height;
    int width;
    vector<pair<Vector2i, Sprite>> tiles;
};
