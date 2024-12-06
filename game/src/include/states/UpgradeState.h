#pragma once
#include "states/State.h"

class UpgradeState : public State
{
public:
    UpgradeState(RenderWindow* window);
    ~UpgradeState() override = default;

    States tick(float deltaTime) override;
    void draw() const override;

protected:
    void begin() override;
    void end() override;

private:
};
