#include "world/Wall.h"
#include <SFML/Graphics/RectangleShape.hpp>

Wall::Wall(float const x, float const y)
{
    vector<pair<int, int>> coords{{7, 0}, {7, 1}, {7, 2}, {7, 3}};
    auto [row, col] = TextureManager::randomTilePos(25, coords);

    setTexture(TextureManager::getInstance().getTexturePos("assets/tiles.png", row, col));
    setPosition(x, y);
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setHitbox(new sf::RectangleShape(Vector2f(10, 10)));
}
