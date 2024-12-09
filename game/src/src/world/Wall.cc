#include "world/Wall.h"

Texture Wall::texture;

Wall::Wall(float const x, float const y) : Sprite()
{
    setTexture(TextureManager::getInstance().getTexture("assets/wall.png"));
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
