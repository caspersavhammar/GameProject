#include "weapons/Attack.h"
#include "managers/CollisionManager.h"

Attack::Attack(sf::Rect<int> pos)
{
    setTextureRect(pos);
};

void Attack::on_collision(Entity& other)
{
    cout << "Collition!";

    CollisionManager cm{CollisionManager::getInstance()};
    cm.removeEntity(this);
}

Attack::~Attack()
{
    delete this;
}
