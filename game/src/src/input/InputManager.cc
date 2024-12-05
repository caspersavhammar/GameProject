#include "input/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

void InputManager::tick()
{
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

    if (Keyboard::isKeyPressed(Keyboard::P) || Keyboard::isKeyPressed(Keyboard::Pause))
    {
        // Pause the game.
    }
}

void InputManager::notify()
{
    // if (currentGState == GamePlay)
    // {
    //     // Skicka vidare input till Player.
    // }
    // else if (currentGState == MainMenu)
    // {
    //     // ...
    // }
    // else if (currentGState == Pause)
    // {
    // }
}
