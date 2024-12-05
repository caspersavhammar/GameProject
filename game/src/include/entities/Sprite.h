#pragma once

#include "../Common.h"

class Sprite
{
public:
    Sprite() = default;
    Sprite(Vector2<float> pos, string path);
    virtual ~Sprite() = default;

protected:
    sf::Vector2<float> position;
    std::string path;
    sf::Texture texture;
};
