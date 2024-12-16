#include "weapons/Sword.h"

Sword::Sword(CollisionManager& cm, Player* player) : Weapon(cm, player, 10) {}
void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f const targetPos, Vector2f const direction)
{
    CollisionManager cm{CollisionManager::getInstance()};
    Slash* slash = new Slash(player->getPosition(), targetPos, direction, player);
    cm.addCollider(slash);
}
