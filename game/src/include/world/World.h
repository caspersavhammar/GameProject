#pragma once

#include "Grass.h"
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

    vector<pair<Vector2i, Sprite>> getWorld() const;

private:
    string name;
    int height{};
    int width{};

    vector<vector<char>> data;
    vector<pair<Vector2i, Sprite>> world{};

    void load();
    void parse();
    void addTree(int x, int y, char type);
    bool tileExists(Vector2i const& coord) const;
};
