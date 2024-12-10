#include "weapons/Attack.h"
#include "managers/CollisionManager.h"
#include "managers/TextureManager.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Texture.hpp>

void Attack::on_collision(Entity& other)
{
    CollisionManager cm{CollisionManager::getInstance()};
    cm.removeEntity(this);
}

Attack::Attack(Vector2f startPos, Vector2f targetPos, sf::Shape* shape, float ttl, int damage, Entity* owner) :
    ttl{ttl}, targetPos{targetPos}, damage{damage}, owner{owner}
{
}

Attack::~Attack()
{
    delete this;
}
