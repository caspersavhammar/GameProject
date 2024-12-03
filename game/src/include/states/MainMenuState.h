#pragma once
#include "State.h"

class MainMenuState : public State
{
public:
    MainMenuState(RenderWindow* window);

private:
    void begin() override;
    void end() override;
};
