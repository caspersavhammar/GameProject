#include "managers/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

void InputManager::tick()
{
    events.clear();

    input.x = 0.f;
    input.y = 0.f;

    attackJustPressed = false;
    pauseJustPressed = false;
    shootJustPressed = false;
    enterJustPressed = false;
    escapeJustPressed = false;

    handleKeyboardInput();
    handleMouseInput();

    if (input.x != 0 || input.y != 0)
        events.push_back({InputEvent::Move, {input.x, input.y}, {0, 0}});

    if (shootJustPressed)
        events.push_back({InputEvent::Shoot, {0, 0}, mousePos});

    if (attackJustPressed)
        events.push_back({InputEvent::Attack, {0, 0}, {0, 0}});
    if (pauseJustPressed)
        events.push_back({InputEvent::Pause, {0, 0}, {0, 0}});
    if (enterJustPressed)
        events.push_back({InputEvent::Enter, {0, 0}, {0, 0}});
    if (escapeJustPressed)
        events.push_back({InputEvent::Escape, {0, 0}, {0, 0}});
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

    // Flags to make sure that the keys are only pressed once, and not continously held down.
    if (Keyboard::isKeyPressed(Keyboard::Space))
    {
        if (!attackPressed)
        {
            attackJustPressed = true;
        }
        attackPressed = true;
    }
    else
    {
        attackPressed = false;
    }

    if (Keyboard::isKeyPressed(Keyboard::P))
    {
        if (!pausePressed)
        {
            pauseJustPressed = true;
        }
        pausePressed = true;
    }
    else
    {
        pausePressed = false;
    }

    if (Keyboard::isKeyPressed(Keyboard::Enter))
    {
        if (!enterPressed)
        {
            enterJustPressed = true;
        }
        enterPressed = true;
    }
    else
    {
        enterPressed = false;
    }

    if (Keyboard::isKeyPressed(Keyboard::Escape))
    {
        if (!escapePressed)
        {
            escapeJustPressed = true;
        }
        escapePressed = true;
    }
    else
    {
        escapePressed = false;
    }
}

void InputManager::handleMouseInput()
{
    if (sf::Mouse::isButtonPressed(Mouse::Left))
    {
        if (!shootPressed)
        {
            shootJustPressed = true;
            mousePos = static_cast<sf::Vector2i>(sf::Mouse::getPosition());
        }
        shootPressed = true;
    }
    else
    {
        shootPressed = false;
    }
}
