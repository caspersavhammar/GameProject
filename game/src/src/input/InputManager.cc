#include "../../include/input/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

void InputManager::tick(float delta)
{
    if (!player)
    {
        throw std::logic_error("DEBUG_ERROR! InputManager is unable to connect to Player!");
    }

    input.x = 0.f;
    input.y = 0.f;

    if (Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W))
    {
        // Move Character Up
        input.y = 1.f;
    }

    if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
    {
        // Move Character Left
        input.x = 1.f;
    }

    if (Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S))
    {
        // Move Character Down
        input.y = 1.f;
    }

    if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
    {
        // Move Character Right
        input.x = 1.f;
    }

    if (Keyboard::isKeyPressed(Keyboard::Space))
    {
        // Attack
    }

    if (Mouse::isButtonPressed(Mouse::Left))
    {
        // Shoot
        sf::Vector2i localPosition = Mouse::getPosition();
    }
}

void InputManager::notify()
{
    // Skicka vidare input till Player.
    if (input.x != 0 || input.y != 0)
    {
        player->newDir(input);
    }
}