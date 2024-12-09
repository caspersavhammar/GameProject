#pragma once
#include "Common.h"
#include "enemy/Enemy.h"
#include "managers/TextureManager.h"

class MeleeEnemy : public Enemy
{
public:
    MeleeEnemy() = default;
    MeleeEnemy(Vector2i pos);

    void on_collision(Entity& other) override;
};