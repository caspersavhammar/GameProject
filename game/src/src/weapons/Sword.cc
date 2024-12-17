#include "weapons/Sword.h"

Sword::Sword(CollisionManager& cm, Player* player) : Weapon(cm, player, 10) {}
void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f const targetPos, float const rotation)
{
    CollisionManager cm{CollisionManager::getInstance()};
    Slash* slash = new Slash(player->getPosition(), targetPos, rotation, player);
    cm.addMovableCollider(slash);
}

// void Sword::attack(Vector2f const targetPos) {}
