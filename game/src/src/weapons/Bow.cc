#include "weapons/Bow.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Arrow.h"
#include "weapons/Weapon.h"
#include <chrono>

Bow::Bow(CollisionManager& cm, Player* player) : Weapon(cm, player, 0.5) {}

void Bow::attack(Vector2f targetPos)
{
    if (onCooldown())
        return;

    CollisionManager cm{CollisionManager::getInstance()};
    Arrow* arrow{new Arrow(player->getPosition(), targetPos, player, 200)};
    cm.addCollider(arrow);
}
