#include "world/Wall.h"

Wall::Wall(float const x, float const y) : Sprite()
{
    vector<pair<int, int>> coords{{7, 0}, {7, 1}, {7, 2}, {7, 3}};
    auto [row, col] = TextureManager::randomTilePos(25, coords);

    setTexture(TextureManager::getInstance().getTexturePos("assets/tiles.png", row, col));
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
