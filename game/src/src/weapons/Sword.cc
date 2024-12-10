#include "weapons/Sword.h"
#include "managers/CollisionManager.h"
#include "weapons/Attack.h"

Sword::Sword(CollisionManager& cm, Player* player) : Weapon(cm, player) {}
void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f targetPos)
{
    CollisionManager cm{CollisionManager::getInstance()};
    cm.addCollider(new Attack(sf::IntRect(200, 200, 50, 50)));

    cm.update();
}
