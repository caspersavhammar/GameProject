#include "weapons/Bow.h"

Bow::Bow(CollisionManager& cm, Player* player) : Weapon(cm, player, 0.5) {}

void Bow::attack(Vector2f const targetPos)
{
    if (onCooldown())
        return;

    CollisionManager cm{CollisionManager::getInstance()};
    Arrow* arrow{new Arrow(player->getPosition(), targetPos, player, 200)};
    cm.addMovableCollider(arrow);
}

// void Bow::attack(Vector2f const targetPos, float const rotation) {}
