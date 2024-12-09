#include "../include/enemy/MeleeEnemy.h"

MeleeEnemy::MeleeEnemy(Vector2i pos) : Enemy()
{
    setTexture(TextureManager::getInstance().getTexture("assets/enemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
}

void MeleeEnemy::on_collision(Entity& other) {}