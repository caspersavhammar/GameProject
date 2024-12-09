#pragma once
#include "Common.h"
#include "InputEvents.h"
#include "player/Player.h"
#include "states/State.h"

class InputManager
{
public:
    InputManager();
    void tick(RenderWindow* window);
    const vector<InputEvent>& getEvents() const { return events; }

private:
    void handleKeyboardInput();
    void handleMouseInput(RenderWindow* window);

    vector<InputEvent> events;

    map<InputEvent::Type, bool> pressed;
    map<InputEvent::Type, bool> justPressed;

    Vector2f moveDir;
    Vector2f mousePos;
};
