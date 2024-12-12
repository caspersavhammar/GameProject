#pragma once
#include "enemy/Enemy.h"

class ProjectileEnemy : public Enemy
{
public:
    ProjectileEnemy();

    void on_collision(Collider const& other) override;
    void tick(float const& delta, Vector2f const& playerPos) override;
    void move(float const& delta, Vector2f const& playerPos);

private:
    sf::Clock clock{};
    void loadProjectile();
    void throwProjectile();
};
