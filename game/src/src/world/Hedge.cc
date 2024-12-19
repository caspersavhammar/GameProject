#include "world/Hedge.h"
#include "Common.h"
#include <algorithm>

Hedge::Hedge(float const x, float const y, int const part)
{
    setPosition(x, y);

    vector<int> noHitBox{8, 10, 2, 0};

    if (std::count(noHitBox.begin(), noHitBox.end(), part))
        setHitbox(new RectangleShape(Vector2f(0, 0)));
    else
        setHitbox(new RectangleShape(Vector2f(TILE / 1.2f, TILE / 1.5f)));

    int row{1}; // Default to row 1
    int col{0}; // Default to col 0

    // Map the part number to the correct sprite coordinates
    switch (part)
    {
    case 0:
        row = 1;
        col = 0;
        break; // top left outer
    case 1:
        row = 1;
        col = 1;
        break; // top side
    case 2:
        row = 1;
        col = 2;
        break; // top right outer
    case 3:
        row = 1;
        col = 3;
        break; // left side
    case 4:
        row = 1;
        col = 4;
        break; // middle variant 1
    case 5:
        row = 1;
        col = 5;
        break; // right side
    case 6:
        row = 1;
        col = 6;
        break; // top left inner
    case 7:
        row = 1;
        col = 7;
        break; // top right inner
    case 8:
        row = 2;
        col = 0;
        break; // bottom left outer
    case 9:
        row = 2;
        col = 1;
        break; // bottom side
    case 10:
        row = 2;
        col = 2;
        break; // bottom right outer
    case 11:
        row = 2;
        col = 3;
        break; // middle variant 2
    case 12:
        row = 2;
        col = 4;
        break; // middle variant 3
    case 13:
        row = 2;
        col = 5;
        break; // middle variant 4
    case 14:
        row = 2;
        col = 6;
        break; // bottom left inner
    case 15:
        row = 2;
        col = 7;
        break; // bottom right inner
    }

    setTexture(AssetManager::getInstance().getTexturePos("assets/tiles.png", row, col));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);

    CollisionManager::getInstance().addStationaryCollider(this);
}
