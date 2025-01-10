#include "managers/InputManager.h"

using sf::Keyboard;
using sf::Mouse;

InputManager::InputManager()
{
    // Init the list of pressed and just pressed to false.
    for (int i{InputEvent::Move}; i <= InputEvent::Escape; i++)
    {
        InputEvent::Type type{static_cast<InputEvent::Type>(i)};
        pressed[type] = false;
        justPressed[type] = false;
    }
}

bool InputManager::tick(RenderWindow* window)
{
    events.clear();

    moveDir.x = 0.f;
    moveDir.y = 0.f;
    mousePos.x = 0;
    mousePos.y = 0;

    if (!window->hasFocus())
        return true;

    // Set just pressed to false.
    for (int i{InputEvent::Move}; i <= InputEvent::Escape; i++)
    {
        justPressed[static_cast<InputEvent::Type>(i)] = false;
    }

    handleKeyboardInput();
    handleMouseInput(window);

    // If any player movement, send a Move event.
    if (moveDir.x != 0 || moveDir.y != 0)
        events.push_back({InputEvent::Move, {moveDir.x, moveDir.y}, {0, 0}});

    // Check all input events for just pressed events.
    for (int i{InputEvent::Move}; i <= InputEvent::Escape; i++)
    {
        InputEvent::Type type{static_cast<InputEvent::Type>(i)};
        if (!justPressed[type])
            continue;

        // Handle mouse event.
        if (type == InputEvent::Shoot || type == InputEvent::LClick || type == InputEvent::RClick)
            events.push_back({type, {}, {mousePos.x, mousePos.y}});
        // All other events.
        else
            events.push_back({type, {}, {}});
    }
    return true;
}

void InputManager::handleKeyboardInput()
{
    auto checkKey = [this](Keyboard::Key key, InputEvent::Type event)
    {
        if (Keyboard::isKeyPressed(key))
        {
            if (!pressed[event])
            {
                justPressed[event] = true;
            }
            pressed[event] = true;
        }
        else
        {
            pressed[event] = false;
        }
    };

    if (Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W))
        moveDir.y = -1.f;
    if (Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S))
        moveDir.y = 1.f;
    if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
        moveDir.x = -1.f;
    if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
        moveDir.x = 1.f;

    checkKey(Keyboard::Up, InputEvent::Up);
    checkKey(Keyboard::Down, InputEvent::Down);
    checkKey(Keyboard::Left, InputEvent::Left);
    checkKey(Keyboard::Right, InputEvent::Right);
    checkKey(Keyboard::Space, InputEvent::Attack);
    checkKey(Keyboard::P, InputEvent::Pause);
    checkKey(Keyboard::Enter, InputEvent::Enter);
    checkKey(Keyboard::Escape, InputEvent::Escape);
    checkKey(Keyboard::LShift, InputEvent::Dash);
}

void InputManager::handleMouseInput(RenderWindow* window)
{
    Vector2i windowMousePos = Mouse::getPosition(*window);
    mousePos = window->mapPixelToCoords(windowMousePos, window->getView());

    if (Mouse::isButtonPressed(Mouse::Left) && window->hasFocus())
    {
        if (!pressed[InputEvent::Shoot])
        {
            justPressed[InputEvent::Shoot] = true;
            justPressed[InputEvent::LClick] = true;
        }
        pressed[InputEvent::Shoot] = true;
        pressed[InputEvent::LClick] = true;
    }
    else
    {
        pressed[InputEvent::Shoot] = false;
        pressed[InputEvent::LClick] = false;
    }

    if (Mouse::isButtonPressed(Mouse::Right) && window->hasFocus())
    {
        if (!pressed[InputEvent::RClick])
        {
            justPressed[InputEvent::RClick] = true;
        }
        pressed[InputEvent::RClick] = true;
    }
    else
    {
        pressed[InputEvent::RClick] = false;
    }
}
