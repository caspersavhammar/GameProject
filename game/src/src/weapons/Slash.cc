#include "weapons/Slash.h"
#include "Attack.h"
#include "Weapon.h"
#include "managers/CollisionManager.h"
#include "managers/TextureManager.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

Slash::Slash(Vector2f startPos, Vector2f targetPos, Entity* owner) :
    Attack(startPos, targetPos, new RectangleShape{}, float{0.2}, 15, owner)
{
    // shape->setPosition(startPos);
    // shape->setTexture(&TextureManager::getInstance().getTexture("assets/garf.png"));
    setPosition(startPos);
    setTexture(TextureManager::getInstance().getTexture("assets/garf.png"));
    setScale(0.1, 0.1);
}
