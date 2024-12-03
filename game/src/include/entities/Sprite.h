#pragma once

#include "../Common.h"

class Sprite
{
public:
    Sprite() = default;
    virtual ~Sprite() = default;

protected:
    sf::Vector2<float> position;
    std::string path;
    sf::Texture texture;
};
