#include "weapons/Bow.h"

Bow::Bow(CollisionManager& cm, Player* player) : Weapon(cm, player, 0.5) {}

void Bow::attack(Vector2f const targetPos, Vector2f const rotation)
{
    if (onCooldown())
        return;

    CollisionManager cm{CollisionManager::getInstance()};
    Arrow* arrow{new Arrow(player->getPosition(), targetPos, player, 200)};
    cm.addCollider(arrow);
}
