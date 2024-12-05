#include "world/LevelManager.h"

World LevelManager::loadLvl(string const& lvlName)
{
    std::map<Vector2<int>, Sprite> level {};
    int height{0};
    int width{};
    float tileSize{32};

    std::ifstream lvlFile {"levels/" + lvlName};

    if (!lvlFile.is_open())
    {
        std::cerr << "level not found" << std::endl; 
        // kanske borde kasta ett fel istället för cerr
    }

    char c{};
    int x{0};

    while (lvlFile >> c)
    {
        if (c == 'g')
        {
            Grass grass{static_cast<float>(x) * tileSize, static_cast<float>(height) * tileSize};
            level[Vector2<int>{x, height}] = grass; 
        }
        else if (c == 'w')
        {
            Wall wall{static_cast<float>(x) * tileSize, static_cast<float>(height) * tileSize};
            level[Vector2<int>{x, height}] = wall; 
        }

        ++x;
        if (x > width)
        {
            x = width;
        }

        if (c == '\n')
        {
            ++height;
            x = 0;
        }
    }

    World world{height, width, level};
    return world;
}
