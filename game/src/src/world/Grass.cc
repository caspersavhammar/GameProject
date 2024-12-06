#include "world/Grass.h"

Texture Grass::texture;

Grass::Grass(float const x, float const y) : Sprite()
{
    setTexture(TextureManager::getInstance().getTexture("assets/grass.png"));
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
