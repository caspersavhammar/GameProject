#include "states/PauseState.h"

PauseState::PauseState(RenderWindow* window) : State(window, States::Pause)
{
    begin();
}

States PauseState::tick(float delta)
{
    return state;
}

void PauseState::draw() const
{
    window->clear();
    window->display();
}

void PauseState::handleInput(const InputEvent& event) {}

void PauseState::begin() {}

void PauseState::end() {}
