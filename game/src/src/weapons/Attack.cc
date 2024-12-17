#include "weapons/Attack.h"

Attack::Attack(Vector2f const& _startPos, Vector2f const& _targetPos, float const _ttl, float const _speed,
    int const _damage, const Entity* _owner) :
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

void Attack::tick(float const delta)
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
