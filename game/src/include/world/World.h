#pragma once

#include "Common.h"
#include "entities/Sprite.h"
#include <map>

class World
{
public:
    World() = default;
    World(int const height, int const width, vector<pair<Vector2i, Sprite>> const& world);

    void update();

    int getHeight();
    int getWidth();

private:
    int height;
    int width;

    vector<pair<Vector2i, Sprite>> world;
};
