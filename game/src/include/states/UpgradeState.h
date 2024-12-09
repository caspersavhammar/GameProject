#pragma once
#include "states/State.h"

class UpgradeState : public State
{
public:
    UpgradeState(RenderWindow* window);
    ~UpgradeState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;

protected:
    void begin() override;
    void end() override;

private:
};
