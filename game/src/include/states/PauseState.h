#pragma once
#include "states/State.h"

class PauseState : public State
{
public:
    PauseState(RenderWindow* window);
    ~PauseState() override = default;

    States tick(float deltaTime) override;
    void draw() const override;

protected:
    void begin() override;
    void end() override;

private:
};
