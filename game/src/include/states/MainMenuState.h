#pragma once
#include "states/State.h"

class MainMenuState : public State
{
public:
    MainMenuState(RenderWindow* window);
    ~MainMenuState() override = default;

    States tick(float deltaTime) override;
    void draw() const override;

protected:
    void begin() override;
    void end() override;

private:
    sf::RectangleShape bg;
    Font font;
    Text name{TITLE, font};
    Text start{"PLAY", font};
};
