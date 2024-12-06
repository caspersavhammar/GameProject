#include "world/Grass.h"

Texture Grass::texture;

Grass::Grass(float const x, float const y) : Sprite()
{
    if (!texture.loadFromFile("assets/grass.png"))
    {
        throw OpenFileException("assets/grass.png");
    }

    setTexture(texture);
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
