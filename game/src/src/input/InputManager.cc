#include "input/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

void InputManager::tick(RenderWindow* window)
{
    events.clear();

    input.x = 0.f;
    input.y = 0.f;

    mousePos.x = 0;
    mousePos.y = 0;

    attackJustPressed = false;
    pauseJustPressed = false;
    shootJustPressed = false;
    enterJustPressed = false;
    escapeJustPressed = false;

    handleKeyboardInput();
    handleMouseInput(window);

    if (input.x != 0 || input.y != 0)
        events.push_back({InputEvent::Move, {input.x, input.y}});

    if (shootJustPressed)
        events.push_back({InputEvent::Shoot, {}, mousePos}); // TODO: fix the InputEvents constructor

    if (attackJustPressed)
        events.push_back({InputEvent::Attack});
    if (pauseJustPressed)
        events.push_back({InputEvent::Pause});
    if (enterJustPressed)
        events.push_back({InputEvent::Enter});
    if (escapeJustPressed)
        events.push_back({InputEvent::Escape});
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
        enterPressed = false;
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
    }
    else
    {
        escapePressed = false;
    }
}

void InputManager::handleMouseInput(RenderWindow* window)
{
    using sf::Mouse;

    mousePos = Mouse::getPosition(*window);

    if (Mouse::isButtonPressed(Mouse::Left) && window->hasFocus())
    {
        if (!shootPressed)
        {
            shootJustPressed = true;
        }
        shootPressed = true;
    }
    else
    {
        shootPressed = false;
    }
}