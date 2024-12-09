#include "states/UpgradeState.h"

UpgradeState::UpgradeState(RenderWindow* window) : State(window, States::Upgrade)
{
    begin();
}

States UpgradeState::tick(float delta)
{
    return state;
}

void UpgradeState::draw() const
{
    window->clear();
    window->display();
}

void UpgradeState::handleInput(const InputEvent& event) {}

void UpgradeState::begin() {}

void UpgradeState::end() {}
