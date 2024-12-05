#include "input/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

void InputManager::tick()
{
    input.x = 0.f;
    input.y = 0.f;

    handleKeyboardInput();
    handleMouseInput();
    notify();
}

void InputManager::handleKeyboardInput()
{
    if (Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W))
        input.y = -1.f;
    if (Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S))
        input.y = 1.f;
    if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
        input.x = -1.f;
    if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
        input.x = 1.f;

    attackPressed = Keyboard::isKeyPressed(Keyboard::Space);
    pausePressed = Keyboard::isKeyPressed(Keyboard::P) || Keyboard::isKeyPressed(Keyboard::Escape);
    enterPressed = Keyboard::isKeyPressed(Keyboard::Enter);
}

void InputManager::handleMouseInput()
{
    shootPressed = Mouse::isButtonPressed(Mouse::Left);
    mousePos = Mouse::getPosition();
}

void InputManager::notify() const
{
    switch (currentState->state)
    {
    case GamePlay:
        break;

    case MainMenu:
        break;

    default:
        break;
    }
}
