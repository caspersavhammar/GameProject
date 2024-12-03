#pragma once

#include "Common.h"

enum States
{
    MainMenu,
    GamePlay,
    Pause,
    Upgrade,
    GameOver,
    Exit,
};

class State
{
public:
    State(RenderWindow* window);
    virtual ~State();

    virtual States tick(float delta) = 0;
    virtual void draw() const = 0;

protected:
    RenderWindow* window;
    virtual void begin() = 0;
    virtual void end() = 0;
};
