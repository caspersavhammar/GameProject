#include "weapons/Attack.h"

Attack::Attack(Vector2f const& _startPos, Vector2f const& _targetPos, float const _ttl, float const _speed,
    int const _damage, const Entity* _owner) :
    damage{_damage}, owner{_owner}, ttl{_ttl}, speed{_speed}, targetPos{_targetPos}
{
    direction = targetPos - _startPos;
    float length{std::sqrt(direction.x * direction.x + direction.y * direction.y)};

    if (length != 0)
    {
        direction.x /= length;
        direction.y /= length;
    }
}

Attack::~Attack()
{
    CollisionManager cm{CollisionManager::getInstance()};
    cm.removeCollider(this);
}

bool Attack::tick(float const delta)
{
    if (dead)
        return false;
    ttl -= delta;
    if (ttl < 0)
    {
        return false;
    }
    return true;
}
