#include "world/Grass.h"

Grass::Grass(float const x, float const y) : Sprite()
{
    vector<pair<int, int>> coords{{0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}};
    auto [row, col] = AssetManager::randomTilePos(95, coords);

    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    setTexture(AssetManager::getInstance().getTexturePos("assets/tiles.png", row, col));
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
