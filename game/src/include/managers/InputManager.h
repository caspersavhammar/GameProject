#pragma once
#include "Common.h"
#include "InputEvents.h"
#include "player/Player.h"
#include "states/State.h"

class InputManager
{
public:
    void tick();

    State* getGameState() const { return currentState; }
    void setGameState(State* state) { currentState = state; }

    const vector<InputEvent>& getEvents() const { return events; }

private:
    void handleKeyboardInput();
    void handleMouseInput();

    vector<InputEvent> events;

    Vector2f input{};
    Vector2i mousePos{};

    // Flags for handling single press keys
    bool attackJustPressed{};
    bool pauseJustPressed{};
    bool shootJustPressed{};
    bool enterJustPressed{};
    bool escapeJustPressed{};

    // Single Keys pressed
    bool attackPressed{};
    bool shootPressed{};
    bool pausePressed{};
    bool enterPressed{};
    bool escapePressed{};

    State* currentState{};
};
