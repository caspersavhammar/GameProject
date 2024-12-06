#pragma once
#include "states/State.h"

class GameOverState : public State
{
public:
    GameOverState(RenderWindow* window);
    ~GameOverState() override = default;

    States tick(float deltaTime) override;
    void draw() const override;

protected:
    void begin() override;
    void end() override;

private:
};
