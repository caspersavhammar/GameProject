#pragma once

#include "Common.h"
#include "entities/Sprite.h"

class Wall : public sf::Sprite
{
public:
    Wall(float const x, float const y);

    sf::Texture getTexture();

    //collitions
private:

    sf::Texture texture;
};