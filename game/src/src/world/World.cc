#include "world/World.h"
#include "managers/UpdateManager.h"
#include <memory>
#include <type_traits>

World::World(string const& name) : name{name}
{
    if (name.empty())
    {
        throw std::invalid_argument("Level name cannot be empty.");
    }

    load();
}
World::~World()
{
    for (auto pair : world)
        world.clear();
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

Vector2f World::getSpawnPoint() const
{
    return spawnPoint;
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
            case '@':
                spawnPoint = Vector2f(xPos, yPos);
                [[fallthrough]];
            case '.':
                world.emplace_back(coord, Grass{xPos, yPos});
                break;
            case 'o':
            case 's':
                addTree(x, y, data[y][x]);
                break;
            case '/':
                addHedge(x, y);
                break;
            case '#':
                Wall* wall{new Wall{xPos, yPos}};
                CollisionManager::getInstance().addStationaryCollider(wall);
                UpdateManager::getInstance().addToUpdateVector(wall);
                world.emplace_back(coord, Wall{xPos, yPos});
                break;
            }
        }
    }
}

void World::addHedge(int x, int y)
{
    bool n{(y > 0 && data[y - 1][x] == '/')};
    bool ne{(y > 0 && x < width - 1 && data[y - 1][x + 1] == '/')};
    bool e{(x < width - 1 && data[y][x + 1] == '/')};
    bool se{(y < height - 1 && x < width - 1 && data[y + 1][x + 1] == '/')};
    bool s{(y < height - 1 && data[y + 1][x] == '/')};
    bool sw{(y < height - 1 && x > 0 && data[y + 1][x - 1] == '/')};
    bool w{(x > 0 && data[y][x - 1] == '/')};
    bool nw{(y > 0 && x > 0 && data[y - 1][x - 1] == '/')};

    Vector2i coord{x, y};
    float xPos{static_cast<float>(x * TILE)};
    float yPos{static_cast<float>(y * TILE)};

    Hedge* hedge = new Hedge{xPos, yPos, calcHedgeType(n, ne, e, se, s, sw, w, nw)};
    CollisionManager::getInstance().addStationaryCollider(hedge);
    world.emplace_back(coord, *hedge);
    delete hedge;
}

int World::calcHedgeType(bool n, bool ne, bool e, bool se, bool s, bool sw, bool w, bool nw)
{
    // Outer corners
    if (!n && !w && e && s)
        return 0; // top left outer
    if (!n && !e && w && s)
        return 2; // top right outer
    if (!s && !w && e && n)
        return 8; // bottom left outer
    if (!s && !e && w && n)
        return 10; // bottom right outer

    // Straight edges
    if (!n && w && e && s)
        return 1; // top side
    if (!s && w && e && n)
        return 9; // bottom side
    if (n && !w && e && s)
        return 3; // left side
    if (n && w && !e && s)
        return 5; // right side

    // Inner corners
    if (n && w && e && s && !se)
        return 6; // top left inner
    if (n && w && e && s && !sw)
        return 7; // top right inner
    if (n && w && e && s && !ne)
        return 14; // bottom left inner
    if (n && w && e && s && !nw)
        return 15; // bottom right inner

    // Middle variants
    if (n && w && e && s)
    {
        // Random middle variant
        int randomMiddle{rand() % 4};
        return randomMiddle == 0 ? 4 : randomMiddle + 10;
    }

    return 4; // Default middle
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

            Tree* tree{};
            if (type == 'o')
                tree = new Oak{xPos, yPos, part};

            else
            {
                tree = new Oak{xPos, yPos, part};
            };
            CollisionManager::getInstance().addStationaryCollider(tree);
            world.emplace_back(coord, *tree);
            delete tree;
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
