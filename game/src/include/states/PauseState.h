#pragma once
#include "states/State.h"

class PauseState : public State
{
public:
    PauseState(RenderWindow* window);
    ~PauseState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;

protected:
    void begin() override;
    void end() override;

private:
};
