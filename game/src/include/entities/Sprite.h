#pragma once

#include "Common.h"

class Sprite
{
public:
    Sprite() = default;
    Sprite(Vector2f pos, string path);
    virtual ~Sprite() = default;

protected:
    Vector2f position;
    std::string path;
    sf::Texture texture;
};
