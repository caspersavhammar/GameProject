#include "world/Wall.h"

Wall::Wall(float const x, float const y) : Sprite()
{
    if (!texture.loadFromFile("assets/wall.png"))
    {
        std::logic_error("Filen laddades inte i Wall");
    }
    this->setTexture(texture);
    this->setPosition(x, y);
}

sf::Texture Wall::getTexture()
{
    return texture;
}