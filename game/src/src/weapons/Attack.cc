#include "weapons/Attack.h"
#include "managers/CollisionManager.h"

Attack::Attack(Vector2f _startPos, Vector2f _targetPos, float _ttl, float _speed, int _damage, Entity* _owner) :
    ttl{_ttl}, damage{_damage}, speed{_speed}, targetPos{_targetPos}, owner{_owner}
{
    direction = targetPos - _startPos;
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
