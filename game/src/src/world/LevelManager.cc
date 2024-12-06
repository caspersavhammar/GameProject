#include "world/LevelManager.h"

World LevelManager::loadLvl(string const& lvlName)
{
    if (lvlName.empty())
    {
        throw std::invalid_argument("Level name cannot be empty.");
    }

    vector<pair<Vector2i, Sprite>> level{};
    int height{};
    int width{};

    std::ifstream lvlFile{"levels/" + lvlName};
    if (!lvlFile.is_open())
    {
        throw OpenFileException(lvlName);
    }

    for (string line; getline(lvlFile, line);)
    {
        int x{};
        for (char c : line)
        {
            Vector2i coord{x, height};

            float xPos{static_cast<float>(x * TILE)};
            float yPos{static_cast<float>(height * TILE)};

            switch (c)
            {
            case 'g':
                level.emplace_back(coord, Grass{xPos, yPos});
                break;
            case 'w':
                level.emplace_back(coord, Wall{xPos, yPos});
                break;
            }

            width = std::max(width, ++x);
        }

        ++height;
    }

    lvlFile.close();
    return World{height, width, level};
}
