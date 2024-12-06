#include "world/Wall.h"

Texture Wall::texture;

Wall::Wall(float const x, float const y) : Sprite()
{
    if (!texture.loadFromFile("assets/wall.png"))
    {
        throw OpenFileException("assets/wall.png");
    }

    setTexture(texture);
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
