#include "weapons/Attack.h"
#include <SFML/Graphics/RectangleShape.hpp>

Attack::Attack(Vector2f const& _startPos, Vector2f const& _targetPos, float const _ttl, float const _speed,
    int const _damage, const Entity* _owner) :
    damage{_damage}, owner{_owner}, ttl{_ttl}, speed{_speed}, targetPos{_targetPos}
{
    setHitbox(new sf::RectangleShape(Vector2f(10, 10)));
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
