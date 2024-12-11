#pragma once
#include "enemy/Enemy.h"

class ProjectileEnemy : public Enemy
{
public:
    ProjectileEnemy();

    void on_collision(Entity& other) override;
    void tick(float const& delta, Vector2f const& playerPos) override;
    void move(float const& delta, Vector2f const& playerPos);

private:
    void loadProjectile();
    void throwProjectile();
    sf::Clock projectileCountdowntimer{};
    float requiredDistance;
    bool playerWithinDistance;

    // Weapon weapon;
};