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

    States tick(float delta);
    void draw() const;

protected:
    RenderWindow* window;

private:
    virtual void begin() = 0;
    virtual void end() = 0;
};
