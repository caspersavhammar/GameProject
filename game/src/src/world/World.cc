#include "world/World.h"


World::World(int const height, int const width, std::map<Vector2<int>, Sprite> const& world)
: height{height}, width{width}, world{world}
{};

void World::update()
{
    //iterara genom map:en world och updatera varje element beroende på vilken klass de har (dymanic_cast)
    return;
}


int World::getHeight()
{
    return height;
}

int World::getWidth()
{
    return width;
}