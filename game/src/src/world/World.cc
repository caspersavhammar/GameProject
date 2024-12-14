#include "world/World.h"

World::World(string const& name) : name{name}
{
    if (name.empty())
    {
        throw std::invalid_argument("Level name cannot be empty.");
    }

    load();
}

int World::getHeight() const
{
    return height * TILE;
}

int World::getWidth() const
{
    return width * TILE;
}

Vector2f World::getWorldSize() const
{
    return {static_cast<float>(width * TILE), static_cast<float>(height * TILE)};
}

vector<pair<Vector2i, Sprite>> World::getWorld() const
{
    return world;
}

void World::load()
{
    std::ifstream file{"levels/" + name};

    if (!file.is_open())
        throw OpenFileException(name);

    for (string line; getline(file, line);)
    {
        vector<char> row;

        for (char c : line)
            row.push_back(c);

        width = std::max(width, static_cast<int>(row.size()));
        data.push_back(row);
        ++height;
    }

    file.close();
    parse();
}

void World::parse()
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            Vector2i coord{x, y};

            if (tileExists(coord))
                continue;

            float xPos = static_cast<float>(x * TILE);
            float yPos = static_cast<float>(y * TILE);

            switch (data[y][x])
            {
            case '.':
                world.emplace_back(coord, Grass{xPos, yPos});
                break;
            case '#':
                world.emplace_back(coord, Wall{xPos, yPos});
                break;
            case 'o':
            case 's':
                addTree(x, y, data[y][x]);
                break;
            }
        }
    }
}

void World::addTree(int x, int y, char type)
{
    // 4x3 tree grid, T at bottom center
    for (int row{-3}; row <= 0; row++)
    {
        for (int col{-1}; col <= 1; col++)
        {
            // Convert grid position to sprite sheet order
            int gridRow{row + 3};            // Convert -3..0 to 0..3
            int gridCol{col + 1};            // Convert -1..1 to 0..2
            int part{gridRow * 3 + gridCol}; // Create a tree part, 0..11

            Vector2i coord{x + col, y + row};
            float xPos{static_cast<float>((x + col) * TILE)};
            float yPos{static_cast<float>((y + row) * TILE)};

            // Erase grass on this tile if it exists
            world.erase(std::remove_if(world.begin(), world.end(),
                            [coord](const auto& tile)
            {
                return tile.first == coord;
            }),
                world.end());

            // Add a tree with the correct sprite number
            if (type == 'o')
                world.emplace_back(coord, Oak{xPos, yPos, part});
            else
                world.emplace_back(coord, Spruce{xPos, yPos, part});
        }
    }
}

bool World::tileExists(Vector2i const& coord) const
{
    return std::find_if(world.begin(), world.end(), [coord](const auto& tile)
    {
        return tile.first == coord;
    }) != world.end();
}
