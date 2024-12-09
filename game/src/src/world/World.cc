#include "world/World.h"

World::World(int const height, int const width, vector<pair<Vector2i, Sprite>>& tiles) :
    height{height}, width{width}, tiles{tiles} {};

// void World::update()
// {
//     // iterara genom map:en world och updatera varje element beroende på vilken klass de har (dymanic_cast)
//     return;
// }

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
