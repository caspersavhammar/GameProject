#pragma once

#include "Common.h"

class TextureManager
{
public:
    static TextureManager& getInstance();
    void loadTexture(string const& path);
    Texture const& getTexture(const std::string& path);

private:
    TextureManager() = default;
    map<string, Texture> textures;
};
