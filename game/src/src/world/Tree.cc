#include "world/Tree.h"

// TODO:
// figure out which treeparts to disable

Tree::Tree(float const x, float const y, int const part)
{
    (void)part;
    setPosition(x, y);

    vector<int> noHitBox{0, 2, 4, 7, 9, 11};

    if (std::count(noHitBox.begin(), noHitBox.end(), part))
        setHitbox(new RectangleShape(Vector2f(0, 0)));
    else
        setHitbox(new RectangleShape(Vector2f(TILE / 1.5f, TILE / 1.5f)));
}

Oak::Oak(float const x, float const y, int const part) : Tree(x, y, part)
{
    // Oak trees are in rows 3-6, columns 0-3
    int row{3 + (part / 3)};
    int col{0 + (part % 3)};

    setTexture(AssetManager::getInstance().getTexturePos("assets/tiles.png", row, col));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}

Spruce::Spruce(float const x, float const y, int const part) : Tree(x, y, part)
{
    // Spruce trees are in rows 3-6, columns 3-6
    int row{3 + (part / 3)};
    int col{3 + (part % 3)};

    setTexture(AssetManager::getInstance().getTexturePos("assets/tiles.png", row, col));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}
