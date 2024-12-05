#include "world/LevelManager.h"

World LevelManager::loadLvl(string const& lvlName)
{
    vector<pair<Vector2i, Sprite>> level{};

    int height{0};
    int width{};
    float tileSize{32};

    std::ifstream lvlFile{"levels/" + lvlName};

    if (!lvlFile.is_open())
    {
        std::cerr << "level not found" << std::endl;
        // kanske borde kasta ett fel istället för cerr
    }

    char c{};
    int x{0};

    while (lvlFile >> c)
    {
        Vector2<int> coord{x, height};
        if (c == 'g')
        {
            Grass grass{static_cast<float>(x) * tileSize, static_cast<float>(height) * tileSize};

            level.push_back(std::make_pair(Vector2i{x, height}, grass));
        }
        else if (c == 'w')
        {
            Wall wall{static_cast<float>(x) * tileSize, static_cast<float>(height) * tileSize};
            level.push_back(std::make_pair(Vector2i{x, height}, wall));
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
