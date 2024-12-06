#include "world/LevelManager.h"

World LevelManager::loadLvl(string const& lvlName)
{
    vector<pair<Vector2i, sf::Sprite>> level{};

    int height{0};
    int width{};
    float tileSize{32};

    std::ifstream lvlFile{"levels/" + lvlName};

    if (!lvlFile.is_open())
    {
        std::cerr << "level not found" << std::endl;
        // kanske borde kasta ett fel istället för cerr
    }

    // char c{};
    string line{};
    int x{0};
    while (getline(lvlFile, line))
    {

        // while (lvlFile >> c)
        for (char c : line)
        {
            //populerar level
            Vector2i coord{x, height};
            // if (c == 'g')
            // {
            //     Grass grass{static_cast<float>(x) * tileSize, static_cast<float>(height) * tileSize};

            //     level.push_back(std::make_pair(Vector2i{x, height}, grass));
            // }
            std::cout << x << " " << height << " " << c << std::endl;
            if (c == 'w')
            {
                Wall wall{static_cast<float>(x) * tileSize, static_cast<float>(height) * tileSize};
                level.push_back(std::make_pair(Vector2i{x, height}, wall));
            }

            // beräknar width
            ++x;
            if (x > width)
            {
                width = x;
            }
        }
        ++height;
    }

    World world{height, width, level};
    return world;
}
