#pragma once
#include "states/State.h"

class GameOverState : public State
{
public:
    GameOverState(RenderWindow* window);
    ~GameOverState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;

protected:
    void begin() override;
    void end() override;

private:
};
