#include "weapons/Sword.h"
#include "managers/CollisionManager.h"
#include "player/Player.h"
#include "weapons/Slash.h"
#include <SFML/Graphics/Rect.hpp>

Sword::Sword(CollisionManager& cm, Player* player) : Weapon(cm, player) {}
void Sword::setup()
{
    return;
};

void Sword::attack(Vector2f targetPos)
{
    CollisionManager cm{CollisionManager::getInstance()};
    Slash* slash = new Slash(player->getPosition(), targetPos, player);
    cm.addCollider(slash);
    cm.update();
}
