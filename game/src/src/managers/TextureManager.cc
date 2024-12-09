#include "managers/TextureManager.h"

TextureManager& TextureManager::getInstance()
{
    static TextureManager instance;
    return instance;
}

void TextureManager::loadTexture(string const& path)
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

Texture const& TextureManager::getTexture(string const& path)
{
    if (textures.find(path) == textures.end())
        loadTexture(path);

    return textures[path];
}
