#pragma once

#include "Grass.h"
#include "Hedge.h"
#include "Tree.h"
#include "Wall.h"
#include <fstream>
#include <iostream>

/** @file World.h
 *  @brief Handles loading and parsing of level files into game worlds.
 */

/** @brief Represents the playable game world. Handles loading from level file aswell. */
class World
{
public:
    /** @brief Create new world from level file.
     *  @param name Name of level file to load.
     */
    World(string const& name);
    ~World();

    /** @brief Get world height in tiles.
     *  @returns Height of world.
     */
    int getHeight() const;

    /** @brief Get world width in tiles.
     *  @returns Width of world.
     */
    int getWidth() const;

    /** @brief Get total world dimensions.
     *  @returns Vector2f containing world size.
     */
    Vector2f getWorldSize() const;

    /** @brief Get player spawn location.
     *  @returns Vector2f containing spawn coordinates.
     */
    Vector2f getSpawnPoint() const;

    /** @brief Get all world tiles.
     *  @returns Vector of tile positions and sprites.
     */
    vector<pair<Vector2i, Sprite>> getWorld() const;

private:
    /** @brief Load level data from file. */
    void load();

    /** @brief Parse loaded data into world tiles. */
    void parse();

    /** @brief Add tree tile to world.
     *  @param x X-coordinate.
     *  @param y Y-coordinate.
     *  @param type Tree variant type.
     */
    void addTree(int x, int y, char type);

    /** @brief Add hedge tile to world.
     *  @param x X-coordinate.
     *  @param y Y-coordinate.
     */
    void addHedge(int x, int y);

    /** @brief Calculate hedge tile variant based on neighbors.
     *  @returns Hedge tile type index.
     */
    int calcHedgeType(bool n, bool ne, bool e, bool se, bool s, bool sw, bool w, bool nw);

    /** @brief Check if tile coordinates exist in world.
     *  @param coord Coordinates to check.
     *  @returns True if coordinates are valid.
     */
    bool tileExists(Vector2i const& coord) const;

    string name;
    int height{};
    int width{};
    Vector2f spawnPoint{WIDTH / 2, HEIGHT / 2};

    vector<vector<char>> data;
    vector<pair<Vector2i, Sprite>> world{};
};
