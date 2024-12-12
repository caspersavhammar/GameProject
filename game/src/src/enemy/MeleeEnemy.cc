#include "enemy/MeleeEnemy.h"
#include "weapons/Attack.h"
#include <cmath>

MeleeEnemy::MeleeEnemy() : Enemy()
{
    setTexture(TextureManager::getInstance().getTexture("assets/meleeEnemy.png"));
    setScale(TILE / getLocalBounds().width, TILE / getLocalBounds().height);
    setOrigin(getLocalBounds().width / 2, getLocalBounds().height / 2);
}

void MeleeEnemy::on_collision(Collider const& other) {}

void MeleeEnemy::tick(float delta, Vector2f const& playerPos)
{
    // Vector2f point1(playerPos);
    // Vector2f point2(getPosition());

    // sf::Vertex line[] = {sf::Vertex(point1, sf::Color::Red), sf::Vertex(point2, sf::Color::Blue)};

    move(delta, playerPos);
}

void MeleeEnemy::move(float delta, Vector2f const& playerPos)
{
    // Update the playerPos at predetermined intervals, rather than every frame
    if (countDown <= 0)
    {
        direction = playerPos - getPosition();

        distance = std::sqrt((playerPos.x - getPosition().x) * (playerPos.x - getPosition().x) +
                             (playerPos.y - getPosition().y) * (playerPos.y - getPosition().y));

        // Normalize the target vector
        if ((direction.x != 0 || direction.y != 0))
        {
            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            direction /= length;
        }

        // Reset the timer
        countDown = updateFrequency;
    }

    // Move the object towards the target at a constant speed
    if (distance > 100.f)
    {
        setPosition(getPosition() + (direction * speed * delta));
    }

    countDown -= delta;
}

void MeleeEnemy::on_collision(Attack const& other)
{
    cout << "Enemy is colliding with atk" << endl;
}
