#include "enemy/MeleeEnemy.h"

MeleeEnemy::MeleeEnemy() : Enemy()
{
    setTexture(TextureManager::getInstance().getTexture("assets/meleeEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
    maxHP = 80;
    currentHP = maxHP;
}