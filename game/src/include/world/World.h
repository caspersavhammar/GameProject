#pragma once

#include "Common.h"
#include "entities/Sprite.h"
#include <map>

class World
{
public:
    World() = default;
    World(int const height, int const width, vector<pair<Vector2i, sf::Sprite>> &tiles);

    // void update();
    vector<pair<Vector2i, sf::Sprite>> getWorld() const;

    int getHeight();
    int getWidth();

private:
    int height;
    int width;

    vector<pair<Vector2i, sf::Sprite>> tiles;
};
