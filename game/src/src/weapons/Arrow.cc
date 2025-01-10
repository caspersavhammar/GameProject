#include "weapons/Arrow.h"
#include "player/Player.h"

Arrow::Arrow(Vector2f const& startPos, Vector2f const& targetPos, const Entity* owner, float const speed) :
    Projectile(startPos, // startPos
        targetPos,       // targetPos
        2.f,             // ttl
        800.f,           // speed
        15,              // damage
        owner)           // owner
{
    // Ta bort sen!
    (void)speed;
    setPosition(startPos);
    setTexture(AssetManager::getInstance().getTexture("assets/arrow.png"));
    setOrigin(getLocalBounds().width, getLocalBounds().height / 2);
    sf::Transformable::setRotation(std::atan2(direction.y, direction.x) * (180 / 3.141592653589793f) + 90);
    move(direction * float{50});

    // Set custom size
    sf::Vector2i desiredSize(8, 64);
    sf::Vector2u textureSize = getTexture()->getSize();
    float scaleX = static_cast<float>(desiredSize.x) / textureSize.x;
    float scaleY = static_cast<float>(desiredSize.y) / textureSize.y;

    setScale(scaleX, scaleY);
}

void Arrow::onCollision(Collider& other)
{
    if (Player* player = dynamic_cast<Player*>(&other))
    {
        if (!dynamic_cast<const Player*>(owner))
        {
            player->takeDamage(damage);
            dead = true;
        }
        return;
    }

    if (Enemy* enemy = dynamic_cast<Enemy*>(&other))
    {
        if (dynamic_cast<const Player*>(owner))
        {
            enemy->onAttacked(damage);
            dead = true;
        }
    }
}
