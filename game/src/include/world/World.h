#pragma once

#include "Common.h"

class World
{
public:
    World() = default;
    World(int const height, int const width, vector<pair<Vector2i, Sprite>>& tiles);

    // void update();
    vector<pair<Vector2i, Sprite>> getWorld() const;

    int getHeight();
    int getWidth();

private:
    int height;
    int width;

    vector<pair<Vector2i, Sprite>> tiles;
};
