#include "weapons/Attack.h"
#include "managers/CollisionManager.h"

Attack::Attack(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner) :
    ttl{ttl}, damage{damage}, speed{speed}, targetPos{targetPos}, owner{owner}
{
    direction = targetPos - startPos;
    float length{std::sqrt(direction.x * direction.x + direction.y * direction.y)};

    if (length != 0)
    {
        direction.x /= length;
        direction.y /= length;
    }
}

void Attack::tick(float delta)
{
    ttl -= delta;
    if (ttl < 0)
    {
        destroy();
    }
}

void Attack::destroy()
{
    CollisionManager cm{CollisionManager::getInstance()};
    cm.removeCollider(this);
}

Attack::~Attack() {}
