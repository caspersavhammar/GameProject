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

/** @brief Load new levels from disk. */
class World
{
public:
    World(string const& name);

    int getHeight() const;
    int getWidth() const;
    Vector2f getWorldSize() const;
    Vector2f getSpawnPoint() const;

    vector<pair<Vector2i, Sprite>> getWorld() const;

private:
    string name;
    int height{};
    int width{};
    Vector2f spawnPoint{WIDTH / 2, HEIGHT / 2};

    vector<vector<char>> data;
    vector<pair<Vector2i, Sprite>> world{};

    void load();
    void parse();
    void addTree(int x, int y, char type);
    void addHedge(int x, int y);
    int calcHedgeType(bool n, bool ne, bool e, bool se, bool s, bool sw, bool w, bool nw);
    bool tileExists(Vector2i const& coord) const;
};
