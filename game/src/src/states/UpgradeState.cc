#include "states/UpgradeState.h"

UpgradeState::UpgradeState(RenderWindow* window) : State(window, States::Upgrade)
{
    begin();
}

States UpgradeState::tick(float deltaTime)
{
    return state;
}

void UpgradeState::draw() const
{
    window->clear();
    window->display();
}

void UpgradeState::begin() {}

void UpgradeState::end() {}
