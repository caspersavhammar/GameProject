#include "input/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

void InputManager::tick()
{
    events.clear();

    input.x = 0.f;
    input.y = 0.f;

    handleKeyboardInput();
    handleMouseInput();

    if (input.x != 0 || input.y != 0)
        events.push_back({InputEvent::Move, {input.x, input.y}});

    if (attackPressed)
        events.push_back({InputEvent::Attack});
    if (pausePressed)
        events.push_back({InputEvent::Pause});
    if (shootPressed)
        events.push_back({InputEvent::Shoot});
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
    escapePressed = Keyboard::isKeyPressed(Keyboard::Escape);
}

void InputManager::handleMouseInput()
{
    shootPressed = Mouse::isButtonPressed(Mouse::Left);
    mousePos = Mouse::getPosition();
}