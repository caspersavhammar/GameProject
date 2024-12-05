#pragma once

#include "Common.h"
#include "entities/Sprite.h"
#include <map>

class World
{
public:
    World() = default;
    World(int const height, int const width, std::map<Vector2<int>, Sprite> const& world);

    void update();

    int getHeight();
    int getWidth();

private:
    int height;
    int width;

    std::map<Vector2<int>, Sprite> world; 
};