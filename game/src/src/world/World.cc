#include "world/World.h"

World::World(int const height, int const width, vector<pair<Vector2i, Sprite>>& tiles) :
    height{height}, width{width}, tiles{tiles} {};

vector<pair<Vector2i, Sprite>> World::getWorld() const
{
    return tiles;
}

int World::getHeight()
{
    return height;
}

int World::getWidth()
{
    return width;
}
