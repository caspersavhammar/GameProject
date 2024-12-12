#include "weapons/Bow.h"
#include "Arrow.h"
#include "Weapon.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"

Bow::Bow(CollisionManager& cm, Player* player) : Weapon(cm, player, 10) {}

void Bow::attack(Vector2f targetPos)
{
    CollisionManager cm{CollisionManager::getInstance()};
    Arrow* arrow{new Arrow(player->getPosition(), targetPos, player, 200)};
    cm.addCollider(arrow);
}
