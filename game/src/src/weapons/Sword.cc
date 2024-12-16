#include "weapons/Sword.h"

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
    cout << "Sword.cc, new slash() created!" << endl;
}
