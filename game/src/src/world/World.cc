#include "world/World.h"

World::World(int const height, int const width, vector<pair<Vector2i, Sprite>>& tiles) :
    height{height}, width{width}, tiles{tiles} {};

vector<pair<Vector2i, Sprite>> World::getWorld() const
{
    return tiles;
}

int World::getHeight()
{
    return height * TILE;
}

int World::getWidth()
{
    return width * TILE;
}

Vector2f World::getWorldSize()
{
    return {static_cast<float>(width * TILE), static_cast<float>(height * TILE)};
}
