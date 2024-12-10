#pragma once

#include "Common.h"
#include "InputEvents.h"

enum States
{
    MainMenu,
    Level,
    GamePlay,
    Pause,
    Upgrade,
    GameOver,
    Exit,
};

class State
{
public:
    State(RenderWindow* window, States state);
    virtual ~State();

    virtual States tick(float delta) = 0;
    virtual void draw() const = 0;
    virtual void handleInput(const InputEvent& event) = 0;

    States getState() const { return state; };

protected:
    RenderWindow* window;
    States const state;
    virtual void begin() = 0;
    virtual void end() = 0;
};
