#include "managers/AssetManager.h"

AssetManager& AssetManager::getInstance()
{
    static AssetManager instance;
    return instance;
}

void AssetManager::loadTexture(string const& path)
{
    if (textures.find(path) != textures.end())
        return;

    Texture texture;
    if (!texture.loadFromFile(path))
    {
        throw OpenFileException(path);
    }
    textures[path] = texture;
}

Texture const& AssetManager::getTexture(string const& path)
{
    if (textures.find(path) == textures.end())
        loadTexture(path);

    return textures[path];
}

Texture const& AssetManager::getTexturePos(string const& path, int row, int col, int width, int height)
{
    string key{path + "_" + std::to_string(row) + "_" + std::to_string(col)};

    // Already calculated
    if (textures.find(key) != textures.end())
        return textures[key];

    // Base texture not loaded
    if (textures.find(path) == textures.end())
        loadTexture(path);

    // Crop and store in cache
    IntRect region(col * width, row * height, width, height);
    Texture& baseTexture = textures[path];
    textures[key].loadFromImage(baseTexture.copyToImage(), region);

    return textures[key];
}

pair<int, int> AssetManager::randomTilePos(int defaultChanse, vector<pair<int, int>> const& coords)
{
    int roll{rand() % 100};
    if (roll < defaultChanse)
        return coords[0];

    int index{(rand() % (static_cast<int>(coords.size()) - 1)) + 1};
    return coords[index];
}

Font const& AssetManager::getFont(string const& path)
{
    if (fonts.find(path) == fonts.end())
        loadFont(path);

    return fonts[path];
}

void AssetManager::loadFont(string const& path)
{
    if (fonts.find(path) != fonts.end())
        return;

    Font font;
    if (!font.loadFromFile(path))
    {
        throw OpenFileException(path);
    }
    fonts[path] = font;
}
