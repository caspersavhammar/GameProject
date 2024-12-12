#include "weapons/Attack.h"
#include "managers/CollisionManager.h"

void Attack::on_collision(Collider const& other) {}

Attack::Attack(Vector2f startPos, Vector2f targetPos, float ttl, float speed, int damage, Entity* owner) :
    ttl{ttl}, targetPos{targetPos}, damage{damage}, owner{owner}, speed{speed}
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
