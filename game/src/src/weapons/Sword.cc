#include "weapons/Sword.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Slash.h"

Sword::Sword(CollisionManager& cm, Player* player) : Weapon(cm, player, 10) {}
void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f targetPos)
{
    CollisionManager cm{CollisionManager::getInstance()};
    Slash* slash = new Slash(player->getPosition(), targetPos, player);
    cm.addCollider(slash);
}
